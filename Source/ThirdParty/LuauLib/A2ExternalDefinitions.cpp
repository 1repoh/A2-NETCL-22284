// A2 glue (not upstream): the script rewrite SandboxEngine runs before compiling a gamemode / prefab script (shipping 0x1446f21d0, which
// drives the Luau Ast parser). Top-level "local Name[: Type] = nil" and "local Name[: Type] = {}" statements (the editor-generated
// "External Definitions" block) become global assignments "Name = nil" / "Name = {}", so the engine can hand the referenced components to
// the script through its environment. Line numbers are preserved. Pure C++ (no UE headers), exported as C for the Luau module.
#include "Luau/Ast.h"
#include "Luau/Parser.h"

#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace
{
	bool IsEmptyInitializer(Luau::AstExpr* Expr, bool& bOutTable)
	{
		if (Expr->is<Luau::AstExprConstantNil>())
		{
			bOutTable = false;
			return true;
		}
		if (Luau::AstExprTable* Table = Expr->as<Luau::AstExprTable>())
		{
			bOutTable = true;
			return Table->items.size == 0;
		}
		return false;
	}

	char* CopyOut(const std::string& Text, size_t* OutSize)
	{
		char* Buffer = static_cast<char*>(std::malloc(Text.size() + 1));
		std::memcpy(Buffer, Text.data(), Text.size());
		Buffer[Text.size()] = 0;
		if (OutSize != nullptr)
		{
			*OutSize = Text.size();
		}
		return Buffer;
	}
}

extern "C" LUAULIB_API int a2luau_rewrite_external_definitions(const char* Source, size_t Size, char** OutSource, size_t* OutSize, char** OutNames)
{
	*OutSource = nullptr;
	*OutNames = nullptr;

	Luau::Allocator Allocator;
	Luau::AstNameTable Names(Allocator);
	Luau::ParseResult Result;
	try
	{
		Result = Luau::Parser::parse(Source, Size, Names, Allocator);
	}
	catch (...)
	{
		return -1; // parse exceptions never cross the C boundary
	}
	if (Result.root == nullptr || !Result.errors.empty())
	{
		return -1;
	}

	// byte offset of every line start
	std::vector<size_t> LineStarts;
	LineStarts.push_back(0);
	for (size_t Index = 0; Index < Size; ++Index)
	{
		if (Source[Index] == '\n')
		{
			LineStarts.push_back(Index + 1);
		}
	}
	auto OffsetOf = [&](const Luau::Position& Position) -> size_t
	{
		if (Position.line >= LineStarts.size())
		{
			return Size;
		}
		const size_t Offset = LineStarts[Position.line] + Position.column;
		return Offset < Size ? Offset : Size;
	};

	struct FEdit
	{
		size_t Begin;
		size_t End;
		std::string Text;
	};
	std::vector<FEdit> Edits;
	std::string RewrittenNames;

	for (Luau::AstStat* Statement : Result.root->body)
	{
		Luau::AstStatLocal* Local = Statement->as<Luau::AstStatLocal>();
		if (Local == nullptr || Local->vars.size == 0 || Local->values.size != Local->vars.size)
		{
			continue;
		}
		std::string Replacement;
		bool bAllEmpty = true;
		for (size_t Index = 0; Index < Local->vars.size; ++Index)
		{
			bool bTable = false;
			if (!IsEmptyInitializer(Local->values.data[Index], bTable))
			{
				bAllEmpty = false;
				break;
			}
			if (!Replacement.empty())
			{
				Replacement += "; ";
			}
			Replacement += Local->vars.data[Index]->name.value;
			Replacement += bTable ? " = {}" : " = nil";
			RewrittenNames += Local->vars.data[Index]->name.value;
			RewrittenNames += "\n";
		}
		if (!bAllEmpty)
		{
			continue;
		}
		const size_t Begin = OffsetOf(Statement->location.begin);
		const size_t End = OffsetOf(Statement->location.end);
		for (size_t Index = Begin; Index < End; ++Index)
		{
			if (Source[Index] == '\n')
			{
				Replacement += "\n"; // keep the line numbers of everything after the statement
			}
		}
		Edits.push_back({ Begin, End, Replacement });
	}

	std::string Output;
	Output.reserve(Size);
	size_t Cursor = 0;
	for (const FEdit& Edit : Edits)
	{
		Output.append(Source + Cursor, Edit.Begin - Cursor);
		Output += Edit.Text;
		Cursor = Edit.End;
	}
	Output.append(Source + Cursor, Size - Cursor);

	*OutSource = CopyOut(Output, OutSize);
	*OutNames = CopyOut(RewrittenNames, nullptr);
	return static_cast<int>(Edits.size());
}

extern "C" LUAULIB_API void a2luau_free(void* Memory)
{
	std::free(Memory);
}

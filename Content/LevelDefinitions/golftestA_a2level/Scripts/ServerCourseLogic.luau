Utilities = require("ServerGolfLogic")

local EventComponent: EventComponent = nil
local Scoreboard: DataTableComponent = nil


local Scoreboard_1: DataTableComponent = nil
local Scoreboard_2: DataTableComponent = nil
local Scoreboard_3: DataTableComponent = nil
local Scoreboard_4: DataTableComponent = nil
local Scoreboard_5: DataTableComponent = nil
local Scoreboard_6: DataTableComponent = nil
local Scoreboard_7: DataTableComponent = nil

local Edit_Up: PhysicalComponent = nil
local Edit_Down: PhysicalComponent = nil
local Edit_Left: PhysicalComponent = nil
local Edit_Right: PhysicalComponent = nil
local Edit_Score_Up: PhysicalComponent = nil
local Edit_Score_Down: PhysicalComponent = nil
local Edit_Toggle: PhysicalComponent = nil
local Edit_Clear: PhysicalComponent = nil
local Edit_Delete: PhysicalComponent = nil

local Scoreboards: { DataTableComponent } = {}



local EventHandlers = {
    ["OnPlayerStartHole"] = function(Data: any)
        Utilities.EnsurePlayerPartOfRows(Data.PlayerID)
        Utilities.EnsurePlayerAtCorrectPosition(Data.PlayerID, Data.HoleIndex)
        log(Utilities.ActiveRows)
        log(Utilities.ActiveRows[Data.PlayerID])
        Utilities.ActiveRows[Data.PlayerID].Score[Data.HoleIndex] = {IsDribble = false, Score = 0}
        Utilities.RedrawScoreboards()
    end,
    ["BallInCup"] = function(Data: any)
        Utilities.EnsurePlayerPartOfRows(Data.PlayerID)

        if(Data.Dribble) then
            Utilities.ActiveRows[Data.PlayerID].Score[Data.Cup] = {IsDribble = true, Score = Data.Time}
        else
            Utilities.ActiveRows[Data.PlayerID].Score[Data.Cup] = {IsDribble = false, Score = Data.Score}
    end

        Utilities.ScoreboardsThatNeedRedrawing[1] = true
        Utilities.ScoreboardsThatNeedRedrawing[2] = true
        Utilities.ScoreboardsThatNeedRedrawing[3] = true
        Utilities.ScoreboardsThatNeedRedrawing[4] = true
        Utilities.ScoreboardsThatNeedRedrawing[5] = true
        Utilities.ScoreboardsThatNeedRedrawing[6] = true
        Utilities.ScoreboardsThatNeedRedrawing[7] = true
        Utilities.ScoreboardsThatNeedRedrawing[8] = true
        Utilities.ScoreboardsThatNeedRedrawing[9] = true
        Utilities.RedrawScoreboards()
    end
}

function BeginPlay()
    -- return
    Scoreboard = Scoreboard_1;
    Scoreboards = {
        Scoreboard_1,
        Scoreboard_2,
        Scoreboard_3,
        Scoreboard_4,
        Scoreboard_5,
        Scoreboard_6,
        Scoreboard_7
    }
    log(Scoreboard.isInDataTransaction);
    Scoreboard.isInDataTransaction = true;

    Utilities.InitializeTables(Scoreboards,  {3, 3, 3, 2, 2, 1, 2})

    EventComponent.serverEventData.Listen(function (Data: any)
        log(`Handling Event: ${Data.EventType}`)
        if EventHandlers[Data.EventType] then
            log("Handling Event")
            EventHandlers[Data.EventType](Data)
        else
            log("Event not handled")
        end
    end)

    EventComponent.serverEventData.Listen(function (Data: any)
        log(`Handling Event: ${Data.EventType}`)
        if EventHandlers[Data.EventType] then
            log("Handling Event")
            EventHandlers[Data.EventType](Data)
        else
            log("Event not handled")
        end
    end)
end
-- Redz Hub (Core Stable) - Blox Fruits Only (No Key)
-- Dark + Orange theme, SaveConfig, Kill GUI, core features
-- IMPORTANT: game updates can change remote names; script uses safe pcall wrappers.

repeat wait() until game:IsLoaded()
local Players = game:GetService("Players")
local RepStorage = game:GetService("ReplicatedStorage")
local RunService = game:GetService("RunService")
local VirtualUser = game:GetService("VirtualUser")
local LocalPlayer = Players.LocalPlayer

-- prevent multiple instances
if _G.RedzHubLoaded then
    return
end
_G.RedzHubLoaded = true

-- state table (all toggles)
local state = {
    AutoFarm = false,
    AutoBoss = false,
    AutoHaki = false,
    AutoSea = false,
    AutoFish = false,
    AutoSellFish = false,
    AutoEquipRod = true,
    ESP_Fruit = false,
    ESP_Chest = false,
    ESP_Player = false,
    ESP_Boss = false,
    AntiAFK = true,
    KillAll = false
}

-- Orion UI
local Orion = (function()
    local ok, lib = pcall(function()
        return loadstring(game:HttpGet("https://raw.githubusercontent.com/shlexware/Orion/main/source"))()
    end)
    if ok and lib then return lib end
    return nil
end)()

-- fallback simple UI if Orion unavailable
if not Orion then
    warn("Orion UI unavailable. Make sure executor has http enabled.")
    Orion = {
        MakeWindow = function() 
            return {
                MakeTab = function() return {
                    AddToggle = function() end,
                    AddButton = function() end,
                    AddLabel = function() end
                } end,
                MakeNotification = function() end,
                Init = function() end
            }
        end
    }
end

local Window = Orion:MakeWindow({Name = "Redz Hub | Core", HidePremium = false, SaveConfig = true, ConfigFolder = "RedzHubCore"})
-- style: dark + orange accent
-- (Orion supports SaveConfig natively)

-- safe remote invoker for common remote CommF_
local function hasCommF()
    return RepStorage:FindFirstChild("Remotes") and RepStorage.Remotes:FindFirstChild("CommF_")
end
local function safeInvoke(...)
    if hasCommF() then
        local ok, res = pcall(function() return RepStorage.Remotes.CommF_:InvokeServer(...) end)
        return ok and res or nil
    end
    return nil
end
local function safeFire(...)
    if hasCommF() then
        pcall(function() RepStorage.Remotes.CommF_:FireServer(...) end)
    end
end

-- helper: get character safely
local function Char()
    return LocalPlayer.Character or LocalPlayer.CharacterAdded:Wait()
end

-- Anti AFK setup
if state.AntiAFK then
    LocalPlayer.Idled:Connect(function()
        VirtualUser:Button2Down(Vector2.new(0,0), workspace.CurrentCamera.CFrame)
        wait(1)
        VirtualUser:Button2Up(Vector2.new(0,0), workspace.CurrentCamera.CFrame)
    end)
end

-- teleport helper
local function teleportToCF(cf)
    pcall(function()
        local c = Char()
        if c and c:FindFirstChild("HumanoidRootPart") then
            c.HumanoidRootPart.CFrame = cf
        end
    end)
end

-- equip tool helper
local function equipIfHave(names)
    pcall(function()
        local backpack = LocalPlayer:FindFirstChild("Backpack")
        for _,n in ipairs(names) do
            if backpack and backpack:FindFirstChild(n) then
                LocalPlayer.Character.Humanoid:EquipTool(backpack[n])
                return true
            elseif LocalPlayer.Character and LocalPlayer.Character:FindFirstChild(n) then
                return true
            end
        end
    end)
    return false
end

-- find nearest enemy model
local function findNearestEnemy(filterFn)
    local best, bestd = nil, math.huge
    local ok, desc = pcall(function() return workspace:GetDescendants() end)
    if not ok then return nil end
    for _,v in pairs(desc) do
        if v:IsA("Model") and v:FindFirstChild("Humanoid") and v:FindFirstChild("HumanoidRootPart") then
            local pass = true
            if filterFn then
                pass = pcall(function() return filterFn(v) end)
            end
            if pass then
                local d = (v.HumanoidRootPart.Position - Char().HumanoidRootPart.Position).Magnitude
                if d < bestd then bestd = d best = v end
            end
        end
    end
    return best
end

-- AutoFarm loop
local function startAutoFarmLoop()
    spawn(function()
        while state.AutoFarm and _G.RedzHubLoaded do
            pcall(function()
                local enemy = findNearestEnemy(function(m) return true end)
                if enemy and enemy:FindFirstChild("HumanoidRootPart") then
                    teleportToCF(enemy.HumanoidRootPart.CFrame * CFrame.new(0,5,0))
                    -- attempt server-friendly actions
                    safeInvoke("DamageEnemy", enemy.Name)
                    if enemy:FindFirstChild("Humanoid") then
                        enemy.Humanoid.Health = 0 -- fallback (may not work on updated servers)
                    end
                end
            end)
            wait(0.6)
        end
    end)
end

-- AutoBoss loop (kill named bosses)
local function startAutoBossLoop()
    spawn(function()
        local patterns = {"Boss","Commander","Raid","Red Commander","Giant","Leviathan","Shark"}
        while state.AutoBoss and _G.RedzHubLoaded do
            pcall(function()
                for _,pat in ipairs(patterns) do
                    local target = findNearestEnemy(function(m) return tostring(m.Name):lower():find(pat:lower()) end)
                    if target and target:FindFirstChild("HumanoidRootPart") then
                        teleportToCF(target.HumanoidRootPart.CFrame * CFrame.new(0,6,0))
                        safeInvoke("DamageEnemy", target.Name)
                        if target:FindFirstChild("Humanoid") then target.Humanoid.Health = 0 end
                        wait(0.8)
                    end
                end
            end)
            wait(0.8)
        end
    end)
end

-- Auto Haki (Buso)
local function startAutoHakiLoop()
    spawn(function()
        while state.AutoHaki and _G.RedzHubLoaded do
            pcall(function() safeInvoke("Buso") end)
            wait(2)
        end
    end)
end

-- Auto Sea Beast killer
local function startAutoSeaLoop()
    spawn(function()
        while state.AutoSea and _G.RedzHubLoaded do
            pcall(function()
                for _,v in pairs(workspace:GetChildren()) do
                    if v:IsA("Model") and (v.Name:lower():find("sea") or v.Name:lower():find("beast") or v.Name:lower():find("leviathan") or v.Name:lower():find("shark")) then
                        if v:FindFirstChild("HumanoidRootPart") then
                            teleportToCF(v.HumanoidRootPart.CFrame * CFrame.new(0,40,0))
                            if v:FindFirstChild("Humanoid") then v.Humanoid.Health = 0 end
                        end
                    end
                end
            end)
            wait(1)
        end
    end)
end

-- Auto Fishing + Auto Sell
local function startAutoFishLoop()
    spawn(function()
        while state.AutoFish and _G.RedzHubLoaded do
            pcall(function()
                if state.AutoEquipRod then
                    equipIfHave({"Shark Rod","Gold Rod","Golden Rod","Rod"})
                end
                safeInvoke("Fishing","StartFish")
                wait(1.2)
                safeInvoke("Fishing","ReelFish")
            end)
            wait(2)
        end
    end)
    -- Auto sell separately
    spawn(function()
        while state.AutoSellFish and _G.RedzHubLoaded do
            pcall(function() safeInvoke("SellFish") end)
            wait(5)
        end
    end)
end

-- Auto Buy Raid Chip / Auto Raid
local function startAutoRaidBuyLoop()
    spawn(function()
        while state.AutoBuyChip and _G.RedzHubLoaded do
            pcall(function() safeInvoke("RaidsNpc","Select","Flame") end) -- example
            wait(5)
        end
    end)
    spawn(function()
        while state.AutoRaid and _G.RedzHubLoaded do
            pcall(function() safeInvoke("RaidsNpc","Start") end)
            wait(4)
        end
    end)
end

-- ESP utility
local function createBillboard(part, txt)
    if not part or not part:IsA("BasePart") then return end
    if part:FindFirstChild("RH_ESP") then return end
    local bb = Instance.new("BillboardGui", part)
    bb.Name = "RH_ESP"
    bb.Size = UDim2.new(0,200,0,50)
    bb.AlwaysOnTop = true
    bb.Adornee = part
    local label = Instance.new("TextLabel", bb)
    label.Size = UDim2.new(1,0,1,0)
    label.BackgroundTransparency = 1
    label.Text = txt
    label.TextColor3 = Color3.fromRGB(255,165,0)
    label.TextScaled = true
end

local function clearESP(tag)
    for _,v in pairs(workspace:GetDescendants()) do
        if v:IsA("BasePart") and v:FindFirstChild("RH_ESP") then
            v:FindFirstChild("RH_ESP"):Destroy()
        end
    end
end

local function startESPLoops()
    -- fruits
    spawn(function()
        while state.ESP_Fruit and _G.RedzHubLoaded do
            pcall(function()
                for _,obj in pairs(workspace:GetChildren()) do
                    if obj:IsA("Tool") and tostring(obj.Name):lower():find("fruit") then
                        if obj:FindFirstChild("Handle") then createBillboard(obj.Handle, obj.Name) end
                    end
                end
            end)
            wait(2)
        end
        if not state.ESP_Fruit then clearESP("Fruit") end
    end)
    -- chests & boss & players
    spawn(function()
        while (state.ESP_Chest or state.ESP_Boss or state.ESP_Player) and _G.RedzHubLoaded do
            pcall(function()
                if state.ESP_Chest then
                    for _,c in pairs(workspace:GetDescendants()) do
                        if c:IsA("Model") and tostring(c.Name):lower():find("chest") and c:FindFirstChild("Handle") then
                            createBillboard(c.Handle, c.Name)
                        end
                    end
                end
                if state.ESP_Boss then
                    for _,m in pairs(workspace:GetDescendants()) do
                        if m:IsA("Model") and m:FindFirstChild("HumanoidRootPart") and (tostring(m.Name):lower():find("boss") or tostring(m.Name):lower():find("commander") or tostring(m.Name):lower():find("raid")) then
                            createBillboard(m.HumanoidRootPart, m.Name)
                        end
                    end
                end
                if state.ESP_Player then
                    for _,p in pairs(Players:GetPlayers()) do
                        if p ~= LocalPlayer and p.Character and p.Character:FindFirstChild("HumanoidRootPart") then
                            createBillboard(p.Character.HumanoidRootPart, p.Name)
                        end
                    end
                end
            end)
            wait(1.5)
        end
        if not state.ESP_Chest or not state.ESP_Boss or not state.ESP_Player then clearESP() end
    end)
end

-- Auto collect drops when exist
local function startAutoCollectLoop()
    spawn(function()
        while _G.RedzHubLoaded do
            if _G.RedzHubLoaded and (state.AutoFarm or state.AutoBoss) then
                pcall(function()
                    for _,item in pairs(workspace:GetDescendants()) do
                        if item:IsA("Model") and (item.Name:lower():find("drop") or item.Name:lower():find("fruit")) and item:FindFirstChildWhichIsA("BasePart") then
                            local part = item:FindFirstChildWhichIsA("BasePart")
                            teleportToCF(part.CFrame * CFrame.new(0,2,0))
                        end
                    end
                end)
            end
            wait(1.5)
        end
    end)
end

-- Kill GUI (clean exit)
local function killAll()
    _G.RedzHubLoaded = false
    -- destroy Orion GUI if present
    pcall(function()
        for _,g in pairs(game.CoreGui:GetChildren()) do
            if tostring(g.Name):lower():find("orion") or tostring(g.Name):lower():find("redz") then
                g:Destroy()
            end
        end
    end)
    Orion = nil
    warn("Redz Hub stopped.")
end

-- Build UI (Orion)
local farmTab = Window:MakeTab({Name = "Farm", Icon = "rbxassetid://4483345998", PremiumOnly = false})
local seaTab = Window:MakeTab({Name = "Sea", Icon = "rbxassetid://4483345998", PremiumOnly = false})
local espTab  = Window:MakeTab({Name = "ESP", Icon = "rbxassetid://4483345998", PremiumOnly = false})
local miscTab = Window:MakeTab({Name = "Misc", Icon = "rbxassetid://4483345998", PremiumOnly = false})

farmTab:AddToggle({ Name = "Auto Farm (closest)", Default = false, Callback = function(v)
    state.AutoFarm = v
    if v then startAutoFarmLoop() end
end })

farmTab:AddToggle({ Name = "Auto Boss", Default = false, Callback = function(v)
    state.AutoBoss = v
    if v then startAutoBossLoop() end
end })

miscTab:AddToggle({ Name = "Auto Haki (Buso)", Default = false, Callback = function(v)
    state.AutoHaki = v
    if v then startAutoHakiLoop() end
end })

seaTab:AddToggle({ Name = "Auto Kill Sea Beasts", Default = false, Callback = function(v)
    state.AutoSea = v
    if v then startAutoSeaLoop() end
end })

seaTab:AddToggle({ Name = "Auto Fishing", Default = false, Callback = function(v)
    state.AutoFish = v
    if v then startAutoFishLoop() end
end })

seaTab:AddToggle({ Name = "Auto Sell Fish", Default = false, Callback = function(v)
    state.AutoSellFish = v
    if v then startAutoFishLoop() end -- starts both loops but safe
end })

raidTab = Window:MakeTab({Name = "Raid", Icon = "rbxassetid://4483345998", PremiumOnly = false})
raidTab:AddToggle({ Name = "Auto Buy Raid Chip", Default = false, Callback = function(v)
    state.AutoBuyChip = v
    if v then startAutoRaidBuyLoop() end
end })
raidTab:AddToggle({ Name = "Auto Start Raid", Default = false, Callback = function(v)
    state.AutoRaid = v
    if v then startAutoRaidBuyLoop() end
end })

espTab:AddToggle({ Name = "ESP Fruits", Default = false, Callback = function(v)
    state.ESP_Fruit = v
    if v then startESPLoops() end
end })
espTab:AddToggle({ Name = "ESP Chests", Default = false, Callback = function(v)
    state.ESP_Chest = v
    if v then startESPLoops() end
end })
espTab:AddToggle({ Name = "ESP Players", Default = false, Callback = function(v)
    state.ESP_Player = v
    if v then startESPLoops() end
end })
espTab:AddToggle({ Name = "ESP Boss", Default = false, Callback = function(v)
    state.ESP_Boss = v
    if v then startESPLoops() end
end })

miscTab:AddToggle({ Name = "Anti AFK", Default = true, Callback = function(v)
    state.AntiAFK = v
    if v then
        LocalPlayer.Idled:Connect(function()
            VirtualUser:Button2Down(Vector2.new(0,0), workspace.CurrentCamera.CFrame)
            wait(1)
            VirtualUser:Button2Up(Vector2.new(0,0), workspace.CurrentCamera.CFrame)
        end)
    end
end })

miscTab:AddButton({ Name = "Teleport to Safe Zone", Callback = function()
    -- change coords if different map; example coords
    teleportToCF(CFrame.new(-2523,20,1212))
end })

miscTab:AddButton({ Name = "Kill GUI (stop hub)", Callback = function()
    killAll()
end })

Window:Init()

-- start auto collect loop always (safe)
startAutoCollectLoop()

-- notification
Orion:MakeNotification({Name = "Redz Hub", Content = "Core loaded. Toggle functions in menu.", Time = 5})

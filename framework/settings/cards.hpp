#pragma once
#include "../headers/screen.hpp"
namespace studio {
// Row type. t switch, s numeric slider, m multiselect and c colour.
constexpr Card cards[] = {
    {0, 0, 0, "Targeting",
     "tEnable aiming|tVisible targets only|tIgnore teammates|sField of view|mTarget bones|sMin accuracy|cAim "
     "color|cFOV color"},
    {0, 0, 6, "Aim response",
     "tSmooth movement|tPrediction|tRecoil control|sSmoothing|mResponse curve|sPrediction time|cResponse "
     "color"},
    {0, 0, 1, "Advanced", "tShow radius|tDraw aim point|tDynamic FOV|sRadius|cPoint color"},
    {0, 1, 5, "Target selection", "tHead|tChest|tNearest bone|sPriority"},
    {0, 1, 1, "Activation",
     "tHold to activate|tOnly while aiming|tOnly while firing|sDelay|mAim weapons|sRelease delay|cActive "
     "color"},
    {0, 1, 2, "Target limits",
     "tDistance check|tSkip friends|tIgnore inactive|sMax distance|mTarget classes|sLock time|cLock "
     "color|cWarning color"},
    {1, 0, 5, "Player overlay",
     "tEnable overlay|tNames|tHealth bars|sMax distance|mESP elements|sLine width|cVisible color|cHidden "
     "color"},
    {1, 0, 2, "Character details",
     "tSkeleton|tArmor|tWeapon name|sText size|mDetails|sOpacity|cDetails color"},
    {1, 0, 6, "Labels", "tDistance|tIdentifier|tTeam|sText spacing|cLabel color"},
    {1, 1, 2, "World overlay", "tVehicles|tPickups|tObjects|sObject distance|cObject color"},
    {1, 1, 0, "Markers",
     "tOffscreen arrows|tDistance labels|tHead marker|sMarker size|mMarker style|sEdge margin|cMarker "
     "color|cArrow color"},
    {1, 1, 5, "Preview", "tShow preview|tOutline|tShow distance|sPreview zoom"},
    {2, 0, 6, "General",
     "tShow radius|tShow crosshair|tDynamic radius|sRadius|mIndicator style|sLine width|cIndicator color"},
    {2, 1, 2, "Filters",
     "tExclude friends|tExclude team|tVisible only|sDistance|mTarget classes|sOpacity|cHighlight color"},
    {3, 0, 1, "Activation",
     "tEnable trigger|tHold to activate|tOnly while aiming|sDelay|mTrigger mode|sRelease delay|cReady "
     "color|cActive color"},
    {3, 0, 0, "Conditions",
     "tVisibility check|tDistance check|tIgnore teammates|sMax distance|mAllowed weapons|sMin accuracy"},
    {3, 0, 3, "Timing", "tRandom timing|tUse cooldown|sCooldown"},
    {3, 1, 5, "Target filters", "tPlayers|tVehicles|tIgnore friends|sPriority"},
    {3, 1, 6, "Response",
     "tSingle action|tBurst mode|tStop on release|sBurst length|mResponse mode|sCooldown time|cResponse "
     "color"},
    {3, 1, 2, "Notifications", "tSound alerts|tReady indicator|sVolume|cIndicator color"},
    {4, 0, 2, "Player",
     "tAuto sprint|tFast recovery|tNo ragdoll|sRecovery speed|mPlayer mode|sHealth limit|cPlayer color"},
    {4, 0, 1, "Movement", "tAuto jump|tAir control|tKeep momentum|sMovement speed|mSpeed profile"},
    {4, 0, 5, "Camera",
     "tFree camera|tSmooth camera|tDynamic field of view|sCamera speed|sField of view|cFocus color"},
    {4, 1, 2, "Interactions", "tAuto pickup|tQuick use|tExtended reach|sInteraction range"},
    {4, 1, 5, "World",
     "tClear weather|tHide fog|tFreeze time|sBrightness|mWeather types|sTime of day|cSky tint|cAmbient tint"},
    {4, 1, 0, "Indicators", "tShow position|tShow distance|sSize|cIndicator color"},
    {5, 0, 2, "Interface",
     "tCompact controls|tShow hints|tRemember tab|sInterface opacity|mUI sections|sContent scale|cUI "
     "accent|cPanel tint"},
    {5, 0, 2, "Notifications", "tShow notifications|tSound alerts|tStatus messages|sVolume|mAlert channels"},
    {5, 0, 6, "Controls",
     "tHold activation|tIgnore repeated input|tShow keybinds|sInput delay|mInput mode|sRepeat delay"},
    {5, 1, 3, "Appearance", "tAccent highlights|tPanel borders|tReadable labels|sContrast|cText color"},
    {5, 1, 5, "Overlay",
     "tShow online admins|tShow hotkeys|tShow watermark|sOverlay opacity|mWatermark data|sOverlay "
     "scale|cOverlay color"},
    {5, 1, 3, "Preferences",
     "tRemember position|tRestore selection|tConfirm actions|sUpdate interval|mRestore options|sSave "
     "interval|cHighlight color"}};
inline std::vector<std::string> options(int n) {
    switch (n) {
    case 0:
        return {"Head", "Chest", "Pelvis"};
    case 1:
        return {"Linear", "Smooth", "Adaptive"};
    case 6:
        return {"Box", "Health", "Name", "Distance", "Armor", "Weapon"};
    case 7:
        return {"Name", "Health", "Skeleton", "Weapon"};
    case 10:
    case 12:
        return {"Circle", "Triangle", "Diamond"};
    case 14:
    case 18:
        return {"Single", "Burst", "Hold"};
    case 24:
        return {"Clear", "Clouds", "Rain", "Snow"};
    case 26:
        return {"Sidebar", "Header", "Panels", "Footer"};
    case 27:
        return {"Sound", "Popup", "Status"};
    case 28:
        return {"Hold", "Toggle", "Always"};
    case 30:
        return {"FPS", "Latency", "Time", "Name"};
    case 31:
        return {"Position", "Page", "Values"};
    case 20:
    case 21:
        return {"Normal", "Fast", "Custom"};
    case 5:
    case 13:
        return {"Player", "Vehicle", "Object"};
    default:
        return {"Pistol", "Rifle", "SMG", "Shotgun", "Sniper"};
    }
}
} // namespace studio
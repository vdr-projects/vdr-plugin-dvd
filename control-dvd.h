/*
 * DVD Player plugin for VDR
 *
 * Copyright (C) 2001.2002 Andreas Schultz <aschultz@warp10.net>
 *
 * This code is distributed under the terms and conditions of the
 * GNU GENERAL PUBLIC LICENSE. See the file COPYING for details.
 *
 */

#ifndef VDR_DVD_CONTROL_DVD_H
#define VDR_DVD_CONTROL_DVD_H

// C++ Standard Library
#include <atomic>
#include <cstdint>
#include <ctime>

// VDR
#include <vdr/keys.h>
#include <vdr/osdbase.h>
#include <vdr/player.h>
#include <vdr/skins.h>
#include <vdr/tools.h>

class cDvdPlayer;

enum class InputProcessType : uint8_t { None, TimeSearch, TitleSearch };

class cDvdPlayerControl : public cControl {
    friend class cDvdPlayer;

  private:
    static bool dvd_active;
    bool displayFrames{false};
    std::atomic<bool> forceDvdNavigation{false}; // the player thread asks IsDvdNavigationForced()
    bool inputHide{true};
    bool lastForward{false};
    bool lastPlay{false};
    bool modeOnly{false};
    bool shown{false};
    std::atomic<bool> visible{false};            // the player thread asks OsdVisible() for each SPU
    std::atomic<const void *> osdTaker{nullptr}; // the player thread takes the OSD for the SPU
    int lastCurrent{-1};
    int lastTotal{-1};
    int lastSpeed{-2}; // an invalid value, so the first mode always shows
    int timeSearchPos{0};
    int timeSearchTime{0};
    int titleSearchNumber{0};
    cString shownTitle;    // in the replay display
    cString reportedTitle; // to cStatus while the display is closed
    InputProcessType inputActive{InputProcessType::None};
    time_t timeoutShow{0};
    [[nodiscard]] auto IsDvdNavigationForced() const -> bool { return forceDvdNavigation; }
    void OsdOpen();
    void OsdClose();
    void ShowTimed(int Seconds = 0);
    void ShowMode();
    auto ShowProgress(bool Initial) -> bool;
    void TimeSearchDisplay();
    void TimeSearchProcess(eKeys Key);
    void TimeSearch();
    void TitleSearchDisplay();
    void TitleSearchProcess(eKeys Key);
    void TitleSearch();
    void UpdateShow(bool force = false);
    // cControl owns the player, the control keeps its type.
    explicit cDvdPlayerControl(cDvdPlayer *Player);

  public:
    cDvdPlayerControl();
    cDvdPlayerControl(const cDvdPlayerControl &) = delete;
    cDvdPlayerControl(cDvdPlayerControl &&) noexcept = delete;
    auto operator=(const cDvdPlayerControl &) -> cDvdPlayerControl & = delete;
    auto operator=(cDvdPlayerControl &&) noexcept -> cDvdPlayerControl & = delete;
    ~cDvdPlayerControl() override;
    void Hide() override;
    auto ProcessKey(eKeys Key) -> eOSState override;
    void Show() override;
    // The title line, for skins that show it without the replay display.
    auto GetHeader() -> cString override;
    static auto DVDActive() -> bool { return dvd_active; }
    auto DvdNavigation(eKeys Key) -> bool;
    auto OsdVisible(const void *me) -> bool;
    auto OsdTaken(const void *me) -> bool;
    auto TakeOsd(const void *owner) -> bool;

  protected:
    void HideOwnOsd();

  private:
    cDvdPlayer *player; // cControl's, never NULL
    cSkinDisplayReplay *displayReplay{nullptr};

  public:
    auto Active() -> bool;
    void Stop();
    // Stops the current replay session (if any).
    void Pause();
    // Pauses the current replay session, or resumes a paused session.
    void Play();
    // Resumes normal replay mode.
    void Forward();
    // Runs the current replay session forward at a higher speed.
    void Backward();
    // Runs the current replay session backwards at a higher speed.
    void SkipSeconds(int Seconds);
    // Skips the given number of seconds in the current replay session.
    // The sign of 'Seconds' determines the direction in which to skip.
    // Use a very large negative value to go all the way back to the
    // beginning of the program chain.
    void Goto(int Seconds);
    // Positions to the given second of the current program chain.
};

#endif // VDR_DVD_CONTROL_DVD_H

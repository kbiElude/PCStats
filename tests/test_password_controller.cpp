#include <gtest/gtest.h>

#include <string>

#include "text_recording_painter.h"
#include "wifi/ui_controllers/password_controller.h"

namespace Wifi = PCStats::Device::Wifi;

namespace
{
    struct PasswordFixture
    {
        PasswordFixture()
            :controller([this] { n_backs++; },
                        [this](const Wifi::WifiNetwork&, const std::string& in_password) { joined_password = in_password; })
        {
            open("Home");
        }

        void open(const char* in_name_ptr)
        {
            Wifi::WifiNetwork network;

            network.is_secured = true;
            network.name       = in_name_ptr;

            controller.open    (network);
            controller.on_enter();
        }

        // True if the screen draws exactly this text somewhere.
        bool shows(const std::string& in_text)
        {
            TextRecordingPainter painter;

            controller.get_screen().draw(painter);

            return painter.has_text(in_text);
        }

        void type(const std::string& in_text)
        {
            for (const char character : in_text)
            {
                controller.on_character_typed(character);
            }
        }

        std::string                             joined_password;
        int                                     n_backs         = 0;
        Wifi::UIControllers::PasswordController controller;
    };

    const std::string BULLET = "\xE2\x80\xA2";
}

TEST(PasswordController, EmptyFieldNamesTheNetwork)
{
    PasswordFixture fixture;

    EXPECT_TRUE(fixture.shows("Password for Home") );

    fixture.type("a");

    EXPECT_FALSE(fixture.shows("Password for Home") );
}

TEST(PasswordController, ShowsTheLastCharacterForASecond)
{
    PasswordFixture fixture;

    fixture.controller.tick(5000);
    fixture.type           ("ab");

    EXPECT_TRUE(fixture.shows(BULLET + "b") );

    fixture.controller.tick(5999);

    EXPECT_TRUE(fixture.shows(BULLET + "b") );

    fixture.controller.tick(6000);

    EXPECT_TRUE(fixture.shows(BULLET + BULLET) );
}

TEST(PasswordController, ShowRevealsTheWholePassword)
{
    PasswordFixture fixture;

    fixture.type                            ("secret");
    fixture.controller.on_visibility_toggled();

    EXPECT_TRUE(fixture.shows("secret") );
    EXPECT_TRUE(fixture.shows("Hide") );
}

TEST(PasswordController, JoinsOnlyWithEightCharactersOrMore)
{
    PasswordFixture fixture;

    fixture.type                        ("1234567");
    fixture.controller.on_join_requested();

    EXPECT_EQ(fixture.joined_password, "");

    fixture.type                        ("8");
    fixture.controller.on_join_requested();

    EXPECT_EQ(fixture.joined_password, "12345678");
}

TEST(PasswordController, StopsAtTheLongestPassphrase)
{
    PasswordFixture fixture;

    fixture.type                        (std::string(70, 'x') );
    fixture.controller.on_join_requested();

    EXPECT_EQ(fixture.joined_password.size(), 63u);
}

TEST(PasswordController, KeepsTheTextForTheSameNetworkOnly)
{
    PasswordFixture fixture;

    fixture.type                            ("abc");
    fixture.open                            ("Home");
    fixture.controller.on_visibility_toggled();

    EXPECT_TRUE(fixture.shows("abc") );

    fixture.open                            ("Other");
    fixture.controller.on_visibility_toggled();

    EXPECT_FALSE(fixture.shows("abc") );
}

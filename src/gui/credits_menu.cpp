//  $Id: credits_menu.cpp 3034 2009-01-23 05:23:22Z hikerstk $
//
//  SuperTuxKart - a fun racing game with go-kart
//  Copyright (C) 2006 Joerg Henrichs
//
//  This program is free software; you can redistribute it and/or
//  modify it under the terms of the GNU General Public License
//  as published by the Free Software Foundation; either version 3
//  of the License, or (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  along with this program; if not, write to the Free Software
//  Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

#include "credits_menu.hpp"

#include <fstream>
#include <stdexcept>
#include <iostream>
#if defined(WIN32) && !defined(__CYGWIN__)
#  define strdup _strdup
#endif

#include "file_manager.hpp"
#include "gui/menu_manager.hpp"
#include "gui/widget_manager.hpp"
#include "utils/translation.hpp"

enum WidgetTokens
{
    WTOK_CREDITS,
    WTOK_QUIT
};


CreditsMenu::CreditsMenu()
{
    std::string filename;
    std::string line;
    std::string credits_text;

    filename = file_manager->getConfigFile("CREDITS");
    std::ifstream file(filename.c_str());

    if( file.is_open() )
    {
        while( !file.eof() )
        {
            getline(file, line);
            credits_text.append(line);
            credits_text.push_back('\n');
        }   // while
        file.close();
    }
    else
    {
        printf("Couldn't load '%s'\n",filename.c_str());
        credits_text.append("CREDIT file was not installed properly!!\n");
        credits_text.append("Please check 'data/CREDITS'!!");
    }


    Widget *credits_wgt = widget_manager->addTextWgt(WTOK_CREDITS, 93, 85, 0, "");
    credits_wgt->setPosition(WGT_DIR_CENTER, 0.0f, WGT_DIR_FROM_TOP, 0.0f);
    //FIXME: maybe I should make scroll names more consistent
    widget_manager->enableWgtScroll(WTOK_CREDITS);
    widget_manager->setWgtRoundCorners(WTOK_CREDITS, WGT_AREA_BOT);
    widget_manager->setWgtYScrollPos(WTOK_CREDITS, WGT_SCROLL_START_BOTTOM);
    widget_manager->setWgtCornerRadius(WTOK_CREDITS, 3);
    widget_manager->setWgtYScrollSpeed(WTOK_CREDITS, -80);
    widget_manager->breakLine();
    
    Widget *space_wgt = widget_manager->addEmptyWgt(WidgetManager::WGT_NONE, 30, 5);
    space_wgt->setPosition(WGT_DIR_CENTER, 0.0f, credits_wgt,
                           WGT_DIR_UNDER_WIDGET, 0.0f, credits_wgt);

    Widget *quit_wgt = widget_manager->addTextButtonWgt(WTOK_QUIT, 30, 7, 12,
                                                      _("Go back to the main menu"));
    quit_wgt->setPosition(WGT_DIR_CENTER, 0.0f, space_wgt,
                          WGT_DIR_UNDER_WIDGET, 0.0f, space_wgt);

    widget_manager->layout(WGT_AREA_TOP);

    //This is done after layout so the widget doesn't gets resized.
    widget_manager->setWgtText(WTOK_CREDITS, 12, credits_text);
}   // CreditsMenu

//-----------------------------------------------------------------------------
CreditsMenu::~CreditsMenu()
{
    widget_manager->reset() ;
}   // ~CreditsMenu

//-----------------------------------------------------------------------------
void CreditsMenu::select()
{
    switch(widget_manager->getSelectedWgt())
    {
        case WTOK_QUIT:
            menu_manager->popMenu();
            break;
    }
}
/* EOF */

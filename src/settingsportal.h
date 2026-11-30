#pragma once

#include "base/dbus.h"

#include <cstdint>
#include <string>

class SettingsPortal
{
public:
    // `servicesConfig` is titanium-services' settings file, read once for
    // the dark mode until the live value arrives.
    SettingsPortal(titanium::base::dbus::Connection *bus, const std::string &servicesConfig);

    bool publish();

    uint32_t version() const { return 1; }

private:
    void readAll(titanium::base::dbus::MethodCall &call) const;
    void read(titanium::base::dbus::MethodCall &call) const;
    void setDarkMode(bool darkMode);
    void refreshAppearance();

    titanium::base::dbus::Connection *m_bus;
    titanium::base::dbus::Object m_object;
    titanium::base::dbus::Proxy m_appearance;
    titanium::base::dbus::Match m_darkModeChanged;
    titanium::base::dbus::NameWatch m_appearanceOwner;
    titanium::base::dbus::PendingCall m_refresh;
    uint32_t m_colorScheme = 2;
};

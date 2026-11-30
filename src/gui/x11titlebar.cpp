#include "x11titlebar.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QEvent>
#include <QGuiApplication>
#include <QStyleHints>
#include <QWidget>
#include <cstdlib>
#include <xcb/xcb.h>

namespace NeovimQt {

static const char cs_portalService[]{ "org.freedesktop.portal.Desktop" };
static const char cs_portalPath[]{ "/org/freedesktop/portal/desktop" };
static const char cs_portalSettings[]{ "org.freedesktop.portal.Settings" };
static const char cs_appearance[]{ "org.freedesktop.appearance" };
static const char cs_colorScheme[]{ "color-scheme" };

static xcb_connection_t* X11Connection() noexcept
{
	auto* x11{ qGuiApp->nativeInterface<QNativeInterface::QX11Application>() };
	return x11 ? x11->connection() : nullptr;
}

/// color-scheme is 0 (no preference), 1 (dark) or 2 (light). Read() wraps
/// it in an extra variant.
static uint PortalColorScheme(QVariant value) noexcept
{
	while (value.metaType() == QMetaType::fromType<QDBusVariant>()) {
		value = value.value<QDBusVariant>().variant();
	}
	return value.toUInt();
}

X11TitleBar::X11TitleBar(QWidget& window) noexcept
	: QObject{ &window }
	, m_window{ window }
{
	if (!X11Connection()) {
		return;
	}
	window.installEventFilter(this);
	connect(qGuiApp->styleHints(), &QStyleHints::colorSchemeChanged, this, &X11TitleBar::update);

	// Ask the desktop portal like GTK does: Qt's color scheme depends on the
	// platform theme and can be wrong. Blocking: needed before the first map.
	QDBusConnection bus{ QDBusConnection::sessionBus() };
	QDBusMessage read{ QDBusMessage::createMethodCall(
		cs_portalService, cs_portalPath, cs_portalSettings, "Read") };
	read << cs_appearance << cs_colorScheme;
	const QDBusMessage reply{ bus.call(read, QDBus::Block, 1000) };
	if (reply.type() == QDBusMessage::ReplyMessage && !reply.arguments().isEmpty()) {
		m_portalColorScheme = PortalColorScheme(reply.arguments().constFirst());
	}
	bus.connect(cs_portalService, cs_portalPath, cs_portalSettings, "SettingChanged", this,
		SLOT(portalSettingChanged(QString, QString, QDBusVariant)));
}

bool X11TitleBar::eventFilter(QObject* watched, QEvent* ev)
{
	// Sent before the window is mapped: no light title bar flash.
	if (watched == &m_window && ev->type() == QEvent::WinIdChange) {
		update();
	}
	return QObject::eventFilter(watched, ev);
}

void X11TitleBar::portalSettingChanged(
	const QString& ns, const QString& key, const QDBusVariant& value)
{
	if (ns == cs_appearance && key == cs_colorScheme) {
		m_portalColorScheme = PortalColorScheme(value.variant());
		update();
	}
}

bool X11TitleBar::isDark() const noexcept
{
	switch (m_portalColorScheme) {
	case 1:
		return true;
	case 2:
		return false;
	default: // no portal or no preference
		return qGuiApp->styleHints()->colorScheme() == Qt::ColorScheme::Dark;
	}
}

void X11TitleBar::update() noexcept
{
	xcb_connection_t* c{ X11Connection() };
	const WId id{ m_window.internalWinId() };
	if (!c || !id) {
		return;
	}
	auto atom = [c](const char* name) noexcept {
		auto* reply{ xcb_intern_atom_reply(c, xcb_intern_atom(c, 0, qstrlen(name), name), nullptr) };
		const xcb_atom_t result{ reply ? reply->atom : xcb_atom_t{ XCB_ATOM_NONE } };
		std::free(reply);
		return result;
	};
	const xcb_atom_t variant{ atom("_GTK_THEME_VARIANT") };
	if (isDark()) {
		xcb_change_property(c, XCB_PROP_MODE_REPLACE, id, variant, atom("UTF8_STRING"), 8, 4, "dark");
	} else {
		xcb_delete_property(c, id, variant);
	}
	xcb_flush(c);
}

} // namespace NeovimQt

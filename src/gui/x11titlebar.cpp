#include "x11titlebar.h"

#include <cstdlib>
#include <QEvent>
#include <QGuiApplication>
#include <QWidget>
#include <xcb/xcb.h>

namespace NeovimQt {

static xcb_connection_t* X11Connection() noexcept
{
	auto* x11{ qGuiApp->nativeInterface<QNativeInterface::QX11Application>() };
	return x11 ? x11->connection() : nullptr;
}

X11TitleBar::X11TitleBar(QWidget& window) noexcept
	: QObject{ &window }
	, m_window{ window }
{
	window.installEventFilter(this);
}

void X11TitleBar::setDark(bool dark) noexcept
{
	if (dark != m_dark) {
		m_dark = dark;
		update();
	}
}

bool X11TitleBar::eventFilter(QObject* watched, QEvent* ev)
{
	// Before the window is mapped, and when it is recreated
	if (watched == &m_window && ev->type() == QEvent::WinIdChange) {
		update();
	}
	return QObject::eventFilter(watched, ev);
}

void X11TitleBar::update() noexcept
{
	xcb_connection_t* c{ X11Connection() };
	const WId id{ m_window.internalWinId() };
	if (!c || !id) {
		return;
	}
	auto atom = [c](const char* name) noexcept
	{
		auto* reply{ xcb_intern_atom_reply(
			c, xcb_intern_atom(c, 0, qstrlen(name), name), nullptr) };
		const xcb_atom_t result{ reply ? reply->atom : xcb_atom_t{ XCB_ATOM_NONE } };
		std::free(reply);
		return result;
	};
	const xcb_atom_t variant{ atom("_GTK_THEME_VARIANT") };
	if (m_dark) {
		xcb_change_property(
			c, XCB_PROP_MODE_REPLACE, id, variant, atom("UTF8_STRING"), 8, 4, "dark");
	}
	else {
		xcb_delete_property(c, id, variant);
	}
	xcb_flush(c);
}

} // namespace NeovimQt

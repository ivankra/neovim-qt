#include "waylandtitlebar.h"

#include <QGuiApplication>
#include <QPalette>
#include <QStyleHints>
#include <QTimer>

namespace NeovimQt {

WaylandTitleBar::WaylandTitleBar(QObject* parent) noexcept
	: QObject{ parent }
{
	setDark(true); // Neovim's default 'background'
}

void WaylandTitleBar::setDark(bool dark) noexcept
{
	if (dark == m_dark) {
		return;
	}
	m_dark = dark;
	if (m_paletteOverridden) {
		QGuiApplication::setPalette(QPalette{});
		m_paletteOverridden = false;
	}
#if QT_VERSION >= QT_VERSION_CHECK(6, 8, 0)
	qGuiApp->styleHints()->setColorScheme(dark ? Qt::ColorScheme::Dark : Qt::ColorScheme::Unknown);
#endif
	// Some platform themes (e.g. qt6ct) ignore the request
	QTimer::singleShot(0, this, &WaylandTitleBar::applyPaletteFallback);
}

void WaylandTitleBar::applyPaletteFallback() noexcept
{
	QPalette palette{ QGuiApplication::palette() };
	if (!m_dark || m_paletteOverridden || palette.color(QPalette::Window).lightness() < 128) {
		return;
	}
	palette.setColor(QPalette::Window, QColor{ 0x2e, 0x2e, 0x32 });
	palette.setColor(QPalette::WindowText, Qt::white);
	palette.setColor(QPalette::Disabled, QPalette::WindowText, QColor{ 0x91, 0x91, 0x93 });
	QGuiApplication::setPalette(palette);
	m_paletteOverridden = true;
}

} // namespace NeovimQt

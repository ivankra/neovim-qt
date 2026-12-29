#pragma once

#include <QObject>

namespace NeovimQt {

/// Dark client-side title bar on Wayland: Qt paints it with the app palette.
class WaylandTitleBar : public QObject
{
	Q_OBJECT
public:
	explicit WaylandTitleBar(QObject* parent) noexcept;

	void setDark(bool dark) noexcept;

private:
	void applyPaletteFallback() noexcept;

	bool m_dark{ false };
	bool m_paletteOverridden{ false };
};

} // namespace NeovimQt

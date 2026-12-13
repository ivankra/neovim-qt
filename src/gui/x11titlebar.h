#pragma once

#include <QObject>

class QWidget;

namespace NeovimQt {

/// Sets _GTK_THEME_VARIANT, which mutter-based WMs use to pick the title bar theme.
class X11TitleBar : public QObject
{
	Q_OBJECT
public:
	explicit X11TitleBar(QWidget& window) noexcept;

	void setDark(bool dark) noexcept;

protected:
	bool eventFilter(QObject* watched, QEvent* ev) override;

private:
	void update() noexcept;

	QWidget& m_window;
	bool m_dark{ true };
};

} // namespace NeovimQt

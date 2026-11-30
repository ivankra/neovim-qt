#pragma once

#include <QDBusVariant>
#include <QObject>

class QWidget;

namespace NeovimQt {

/// Dark title bar on X11 when the color scheme is dark. Qt doesn't set
/// _GTK_THEME_VARIANT, which mutter-based WMs use to pick the theme.
class X11TitleBar : public QObject
{
	Q_OBJECT
public:
	explicit X11TitleBar(QWidget& window) noexcept;

protected:
	bool eventFilter(QObject* watched, QEvent* ev) override;

private slots:
	void portalSettingChanged(const QString& ns, const QString& key, const QDBusVariant& value);

private:
	bool isDark() const noexcept;
	void update() noexcept;

	QWidget& m_window;
	uint m_portalColorScheme{ 0 };
};

} // namespace NeovimQt

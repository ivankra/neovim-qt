#pragma once

#include <QMainWindow>
#include <QPalette>
#include <QSplitter>
#include <QStackedWidget>
#include <QTabBar>
#include <QTimer>

#include "contextmenu.h"
#include "errorwidget.h"
#include "neovimconnector.h"
#include "scrollbar.h"
#include "shell.h"
#include "tabline.h"
#include "treeview.h"

namespace NeovimQt {

class X11TitleBar;
class WaylandTitleBar;

class MainWindow: public QMainWindow
{
	Q_OBJECT
public:
	MainWindow(NeovimConnector* c, QWidget* parent = nullptr) noexcept;

	bool isNeovimAttached() const noexcept { return m_shell && m_shell->isNeovimAttached(); }

	Shell* shell();

	void restoreWindowGeometry();

	bool active() const noexcept { return m_isActive; }
	bool isClosing() const noexcept { return m_inCloseEvent; }
	void emitForceClose() const noexcept;

signals:
	void neovimAttachmentChanged(bool);
	void closing(int);
	void activeChanged(NeovimQt::MainWindow& window);

protected:
	virtual void closeEvent(QCloseEvent *ev) Q_DECL_OVERRIDE;
	virtual void changeEvent(QEvent *ev) Q_DECL_OVERRIDE;
	bool eventFilter(QObject* watched, QEvent* ev) Q_DECL_OVERRIDE;
private slots:
	void neovimSetTitle(const QString &title);
	void neovimWidgetResized();
	void neovimMaximized(bool);
	void neovimForeground();
	void neovimSuspend();
	void neovimRestart(const QString& address);
	void neovimFullScreen(bool);
	void neovimFrameless(bool);
	void neovimGuiCloseRequest(int);
	void neovimExited(int status);
	void neovimError(NeovimConnector::NeovimError);
	void reconnectNeovim();
	void handleNeovimAttachment(bool);
	void neovimIsUnsupported();
	void saveWindowGeometry();
	void handleClosing();

	// GuiAdaptive Color/Font/Style Slots
	void setGuiAdaptiveColorEnabled(bool isEnabled);
	void setGuiAdaptiveFontEnabled(bool isEnabled);
	void setGuiAdaptiveStyle(const QString& style);
	void showGuiAdaptiveStyleList();

private:
	void init(NeovimConnector *);
	bool attachToRestartedNeovim() noexcept;

	NeovimConnector* m_nvim{ nullptr };
	ErrorWidget* m_errorWidget{ nullptr };
	QSplitter* m_window{ nullptr };
	TreeView* m_tree{ nullptr };
	Shell* m_shell{ nullptr };
	QStackedWidget m_stack;

	bool m_inCloseEvent{ false };
	ContextMenu* m_contextMenu{ nullptr };
	ScrollBar* m_scrollbar{ nullptr };
	Tabline* m_tabline{ nullptr };
	int m_exitStatus{ 0 };
	QString m_restartAddress;

	// GuiAdaptive Color/Font/Style
	bool m_isAdaptiveColorEnabled{ false };
	bool m_isAdaptiveFontEnabled{ false };
	QFont m_defaultFont;
	QPalette m_defaultPalette;
	X11TitleBar* m_x11TitleBar{ nullptr };
	WaylandTitleBar* m_waylandTitleBar{ nullptr };

	bool m_isActive{ false };
	QTimer m_snapTimer;
	QSize m_snappedFrom;

	void updateAdaptiveColor() noexcept;
	void updateAdaptiveFont() noexcept;
	void updateSizeHints() noexcept;
	void snapToGrid() noexcept;
};

} // namespace NeovimQt

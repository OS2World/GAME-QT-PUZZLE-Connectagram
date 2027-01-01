/*
	SPDX-FileCopyrightText: 2009 Graeme Gott <graeme@gottcode.org>

	SPDX-License-Identifier: GPL-3.0-or-later
*/

#include "view.h"
#include <algorithm>

#include "board.h"

#include <QMouseEvent>

//-----------------------------------------------------------------------------

View::View(Board* board, QWidget* parent)
	: QGraphicsView(board, parent)
	, m_board(board)
{
	setDragMode(QGraphicsView::ScrollHandDrag);
	viewport()->setCursor(Qt::ArrowCursor);
	setFrameStyle(QFrame::NoFrame);
	setCacheMode(QGraphicsView::CacheBackground);
	setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
	connect(m_board, &Board::started, this, &View::gameStarted);

	// Scale board to be 50% larger than default font
	QFont f = font();
	f.setPixelSize(20);
	qreal h1 = QFontMetrics(f).height();
	qreal h2 = fontMetrics().height() * 1.5;
	m_scale = h2 / h1;
	scale(m_scale, m_scale);
	setRenderHint(QPainter::SmoothPixmapTransform);
}

//-----------------------------------------------------------------------------

void View::resizeEvent(QResizeEvent* event)
{
	QGraphicsView::resizeEvent(event);
	zoom();
}

//-----------------------------------------------------------------------------

void View::zoom()
{
	qreal s = m_scale;
	const QRectF board = m_board->sceneRect();
	if ((window()->isFullScreen() || window()->isMaximized()) && !board.isEmpty()) {
		// fill the screen with a small board; a large one still gets bigger letters and is dragged
		const qreal fit = std::min(viewport()->width() / board.width(), viewport()->height() / board.height());
		s = qBound(m_scale * 1.5, fit, m_scale * 2.5);
	}
	setTransform(QTransform::fromScale(s, s));
	centerOn(board.center());
}

//-----------------------------------------------------------------------------

void View::focusOutEvent(QFocusEvent* event)
{
	m_board->setPaused(true);
	QGraphicsView::focusOutEvent(event);
}

//-----------------------------------------------------------------------------

void View::mouseReleaseEvent(QMouseEvent* event)
{
	QGraphicsView::mouseReleaseEvent(event);
	if (!itemAt(event->pos())) {
		viewport()->setCursor(Qt::ArrowCursor);
	}
}

//-----------------------------------------------------------------------------

void View::gameStarted()
{
	zoom();
}

//-----------------------------------------------------------------------------

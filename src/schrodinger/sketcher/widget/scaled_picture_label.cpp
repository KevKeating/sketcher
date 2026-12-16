#include "schrodinger/sketcher/widget/scaled_picture_label.h"

#include <algorithm>

#include <QEvent>
#include <QPainter>
#include <QPixmap>
#include <QRectF>
#include <QResizeEvent>

namespace schrodinger
{
namespace sketcher
{

ScaledPictureLabel::ScaledPictureLabel(QWidget* parent) : QLabel(parent)
{
    setAlignment(Qt::AlignCenter);
}

void ScaledPictureLabel::setPicture(const QPicture& picture)
{
    m_picture = picture;
    updatePixmap();
}

void ScaledPictureLabel::clearPicture()
{
    setPicture(QPicture());
}

bool ScaledPictureLabel::hasPicture() const
{
    return !m_picture.isNull();
}

void ScaledPictureLabel::setSizeHint(const QSize& size)
{
    m_size_hint = size;
    updateGeometry();
}

QSize ScaledPictureLabel::sizeHint() const
{
    return m_size_hint;
}

QSize ScaledPictureLabel::minimumSizeHint() const
{
    return QSize(0, 0);
}

void ScaledPictureLabel::resizeEvent(QResizeEvent* event)
{
    QLabel::resizeEvent(event);
    updatePixmap();
}

bool ScaledPictureLabel::event(QEvent* event)
{
    if (event->type() == QEvent::DevicePixelRatioChange) {
        updatePixmap();
    }
    return QLabel::event(event);
}

void ScaledPictureLabel::updatePixmap()
{
    const auto target_size = contentsRect().size();
    setPixmap(renderPicture(m_picture, target_size, devicePixelRatioF()));
}

QPixmap ScaledPictureLabel::renderPicture(const QPicture& picture,
                                          const QSize& target_size,
                                          qreal device_pixel_ratio)
{
    const QRectF source_rect = picture.boundingRect();
    if (picture.isNull() || target_size.isEmpty() || source_rect.isEmpty()) {
        return {};
    }
    QPixmap pixmap(target_size * device_pixel_ratio);
    pixmap.setDevicePixelRatio(device_pixel_ratio);
    pixmap.fill(Qt::transparent);
    {
        QPainter painter(&pixmap);
        painter.setRenderHints(QPainter::Antialiasing |
                               QPainter::TextAntialiasing |
                               QPainter::SmoothPixmapTransform);
        const qreal scale =
            std::min(target_size.width() / source_rect.width(),
                     target_size.height() / source_rect.height());
        const auto scaled_size = source_rect.size() * scale;
        // center the picture
        painter.translate((target_size.width() - scaled_size.width()) / 2.0,
                          (target_size.height() - scaled_size.height()) / 2.0);
        painter.scale(scale, scale);
        painter.drawPicture(-source_rect.topLeft(), picture);
    }
    return pixmap;
}

} // namespace sketcher
} // namespace schrodinger

#include "schrodinger/sketcher/widget/scaled_picture_label.moc"

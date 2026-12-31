#include "utf8utils.h"

#include <QStringDecoder>

#include <QDebug>

bool Utf8Utils::isValidUtf8(const QByteArray &data) {
    QStringDecoder decoder(QStringDecoder::Utf8, QStringConverter::Flag::Stateless);
    QString result = decoder(data);
    Q_UNUSED(result);
    return !decoder.hasError();
}

QString Utf8Utils::decode(const QByteArray &data) {
    QStringDecoder decoder(QStringDecoder::Utf8, QStringConverter::Flag::Stateless);
    QString result = decoder(data);
    if (!decoder.hasError()) {
        return result;
    } else {
        // return "<hidden>";
        qDebug() << "Not UTF8: "  << data.toHex(' ');
        return QString::fromLatin1(data);  // or fallback to hex if needed
    }
}

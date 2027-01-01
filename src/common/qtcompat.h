
#pragma once

#include <QtGlobal>
#include <QLocale>
#include <QRegularExpression>
#include <QTimeZone>
#include <QString>

#include <type_traits>

//-----------------------------------------------------------------------------

template<unsigned major, unsigned minor, class T = void>
struct qt_atleast : public std::enable_if<QT_VERSION>=QT_VERSION_CHECK(major, minor, 0), T>
{
};

template<unsigned major, unsigned minor, class T = void>
struct qt_before : public std::enable_if<QT_VERSION<QT_VERSION_CHECK(major, minor, 0), T>
{
};

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

inline QStringList QLocale_uiLanguages()
{
#if QT_VERSION>=QT_VERSION_CHECK(6, 8, 0)
    return QLocale::system().uiLanguages(QLocale::TagSeparator::Underscore);
#else
    auto languages = QLocale::system().uiLanguages();
    for (auto& language: languages) {
        language.replace(QLatin1Char('-'), QLatin1Char('_'));
    }
    return languages;
#endif
}

//-----------------------------------------------------------------------------

template <typename T>
inline QRegularExpressionMatch
matchRegularExpression(const QRegularExpression& re, const T& s)
{
#if QT_VERSION>=QT_VERSION_CHECK(6, 5, 0)
    return re.matchView(s);
#else
    return re.match(s);
#endif
}

//-----------------------------------------------------------------------------

#if QT_VERSION<QT_VERSION_CHECK(6, 5, 0)
template <typename Char, typename... Args>
inline QDebug& operator<<(QDebug& d, const std::basic_string<Char, Args...>& s)
{
    return d << s.c_str();
}
#endif

//-----------------------------------------------------------------------------

#if QT_VERSION<QT_VERSION_CHECK(6, 6, 0)

#include <chrono>

template <typename Rep, typename Period>
inline QDebug& operator<<(QDebug& d, const std::chrono::duration<Rep, Period> dur)
{
    return d << dur.count() << " " << Period::num << "/" << Period::den;
}
#endif

//-----------------------------------------------------------------------------

#if QT_VERSION>=QT_VERSION_CHECK(6, 5, 0)
const auto QTimeZoneUTC = QTimeZone::UTC;
#else
const auto QTimeZoneUTC = Qt::UTC;
#endif

//-----------------------------------------------------------------------------

#if QT_VERSION<QT_VERSION_CHECK(6, 4, 0)
#define QCOMPARE_EQ(computed, baseline) QCOMPARE(computed==baseline, true)
#define QCOMPARE_GT(computed, baseline) QCOMPARE(computed>baseline, true)
#endif

//-----------------------------------------------------------------------------

#if QT_VERSION<QT_VERSION_CHECK(6, 4, 0)
#define QLatin1StringOrView QLatin1String
#define QLatin1StringViewOrStringHeader <QLatin1String>
#else
#define QLatin1StringOrView QLatin1StringView
#define QLatin1StringViewOrStringHeader <QLatin1StringView>
#endif


//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

#if QT_VERSION<QT_VERSION_CHECK(6, 5, 0)
#define QmlIntegrationHeader <QtQml/qqmlregistration.h>
#else
// QtQmlIntegration lives in its own Qt module (Qt6::QmlIntegration). Using
// the older header is preferable for compatibility: it works in all Qt 6
// versions as long as the target links to Qt6::Qml, which it already does.
#define QmlIntegrationHeader <QtQml/qqmlregistration.h>
#endif

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

#if QT_VERSION<QT_VERSION_CHECK(6, 4, 0)
namespace Qt { namespace StringLiterals {

constexpr inline QLatin1StringOrView operator""_L1(const char *str, size_t size)
{
    return QLatin1StringOrView(str, static_cast<qsizetype>(size));
}

constexpr inline QLatin1Char operator""_L1(char c) noexcept
{
    return QLatin1Char(c);
}

inline QString operator""_s(const char16_t *str, size_t size)
{
    return QString::fromUtf16(str, static_cast<qsizetype>(size));
}

inline QByteArray operator""_ba(const char *str, size_t size)
{
    return QByteArray(str, size);
}

} }
#endif

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

#if QT_VERSION<QT_VERSION_CHECK(6, 5, 0)
#include <QDebug>
#define qCFatal(category) QDebug(QtFatalMsg)

// Q_UNREACHABLE_RETURN() was introduced in Qt 6.5 (in qassert.h).
// For older Qt versions, provide an equivalent implementation.
#define Q_UNREACHABLE_RETURN(...) do { Q_UNREACHABLE(); return __VA_ARGS__; } while (false)
#endif

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

#if QT_VERSION<QT_VERSION_CHECK(6, 6, 0)
#define QPromiseEmplaceResult(promise, type, ...) promise->addResult(type(__VA_ARGS__))
#else
#define QPromiseEmplaceResult(promise, type, ...) promise->emplaceResult(__VA_ARGS__)
#endif

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

#ifdef QT_WIDGETS_LIB

//-----------------------------------------------------------------------------

#include <QCheckBox>

//-----------------------------------------------------------------------------

template <typename Functor>
inline QMetaObject::Connection connectCheckBoxStateChanged(
    const QCheckBox* sender, const QObject* context, Functor functor)
{
    return QObject::connect(sender,
#if QT_VERSION>=QT_VERSION_CHECK(6, 8, 0)
                            &QCheckBox::checkStateChanged,
#else
                            &QCheckBox::stateChanged,
#endif
                            context, functor);
}

//-----------------------------------------------------------------------------

#endif // QT_WIDGETS_LIB

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

#ifdef QT_WEBSOCKETS_LIB

//-----------------------------------------------------------------------------

#include <QWebSocket>

//-----------------------------------------------------------------------------

#if QT_VERSION>=QT_VERSION_CHECK(6, 5, 0)
#define QWebSocketErrorOccurred &QWebSocket::errorOccurred
#else
#define QWebSocketErrorOccurred &QWebSocket::error
#endif

//-----------------------------------------------------------------------------

#endif // QT_WEBSOCKETS_LIB

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

#ifdef QT_XML_LIB

//-----------------------------------------------------------------------------

#include <QDomDocument>

//-----------------------------------------------------------------------------

#if QT_VERSION>=QT_VERSION_CHECK(6, 5, 0)

inline QDomDocument::ParseResult
QDomDocumentSetContentsUseNamespaceProcessing(QDomDocument& doc, QIODevice* device)
{
    return doc.setContent(device, QDomDocument::ParseOption::UseNamespaceProcessing);
}

#else // QT_VERSION>=QT_VERSION_CHECK(6, 5, 0)

struct QDomDocumentParseResult {
    bool retval = false;

    QString errorMessage;

    int errorLine = -1;

    int errorColumn = -1;

    inline operator bool() const {
        return retval;
    }
};

inline QDomDocumentParseResult
QDomDocumentSetContentsUseNamespaceProcessing(QDomDocument& doc, QIODevice* device)
{
    QDomDocumentParseResult result;
    result.retval = doc.setContent(device, true, &result.errorMessage,
                                   &result.errorLine, &result.errorColumn);
    return result;
}

#endif // QT_VERSION>=QT_VERSION_CHECK(6, 5, 0)

//-----------------------------------------------------------------------------

#endif // QT_XML_LIB

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

#ifdef QT_GUI_LIB

//-----------------------------------------------------------------------------

#include <QGuiApplication>
#include <QStyleHints>

//-----------------------------------------------------------------------------

inline double getColorDarkness(const QColor &color)
{
    // account for different sensitivity of the human eye to certain colors
    const double threshold = 1.0 - (0.299 * color.red() + 0.587 * color.green() + 0.114 * color.blue()) / 255.0;
    return threshold;
}

//-----------------------------------------------------------------------------

inline bool isDarkColor(const QColor& color)
{
    return getColorDarkness(color) > 0.5;
}

//-----------------------------------------------------------------------------

template <class Target, typename Functor>
inline void connectQStyleHintsColorSchemeChanged(QGuiApplication* app,
                                                 const Target* context,
                                                 Functor functor)
{
#if QT_VERSION>=QT_VERSION_CHECK(6, 5, 0)
    QObject::connect(app->styleHints(), &QStyleHints::colorSchemeChanged,
                     context, functor, Qt::UniqueConnection);
#else
    QObject::connect(app, &QGuiApplication::paletteChanged, context, functor);
#endif
}

//-----------------------------------------------------------------------------

inline bool isDarkMode() {
#if QT_VERSION>=QT_VERSION_CHECK(6, 5, 0)
    switch (qGuiApp->styleHints()->colorScheme())
    {
      case Qt::ColorScheme::Dark:
        return true;
      case Qt::ColorScheme::Light:
        return false;
      case Qt::ColorScheme::Unknown:
        return isDarkColor(QGuiApplication::palette().window().color());
    }

    return false;
#else // QT_VERSION>=QT_VERSION_CHECK(6, 5, 0)
    return isDarkColor(QGuiApplication::palette().window().color());
#endif // QT_VERSION>=QT_VERSION_CHECK(6, 5, 0)
}

//-----------------------------------------------------------------------------

#endif // QT_GUI_LIB

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

#ifdef QT_NETWORK_LIB

//-----------------------------------------------------------------------------

#include <QNetworkRequest>

//-----------------------------------------------------------------------------

#if QT_VERSION<QT_VERSION_CHECK(6, 8, 0)
inline void removeAuthorizationHeaders(QNetworkRequest& request)
{
    request.setRawHeader("Authorization", QByteArray());
}
#else
inline void removeAuthorizationHeaders(QNetworkRequest& request)
{
    auto headers = request.headers();
    headers.removeAll(QHttpHeaders::WellKnownHeader::Authorization);
    request.setHeaders(headers);
}
#endif

//-----------------------------------------------------------------------------

#if QT_VERSION<QT_VERSION_CHECK(6, 3, 0)
#include <QNetworkReply>
// QNetworkReply::requestSent() signal was introduced in Qt 6.3
// Use finished() as a fallback - it fires when the request is sent on older Qt versions
#define QNetworkReplyRequestSent &QNetworkReply::finished
#else
#include <QNetworkReply>
#define QNetworkReplyRequestSent &QNetworkReply::requestSent
#endif

//-----------------------------------------------------------------------------

#if QT_VERSION<QT_VERSION_CHECK(6, 7, 0)
#include <QNetworkReply>
inline bool QNetworkReplyHasRawHeader(QNetworkReply *reply, const char *header)
{
    return reply->hasRawHeader(QByteArray(header));
}
#else
#include <QNetworkReply>
inline bool QNetworkReplyHasRawHeader(QNetworkReply *reply, const char *header)
{
    return reply->hasRawHeader(header);
}
#endif

//-----------------------------------------------------------------------------

#include <QNetworkInformation>

// QNetworkInformation::loadDefaultBackend() and QNetworkInformation::supportedFeatures()
// were introduced in Qt 6.3.
#if QT_VERSION>=QT_VERSION_CHECK(6, 3, 0)

inline bool QNetworkInformationLoadDefaultBackend()
{
    return QNetworkInformation::loadDefaultBackend();
}

inline QNetworkInformation::Features QNetworkInformationSupportedFeatures(const QNetworkInformation *networkInformation)
{
    return networkInformation->supportedFeatures();
}

#else // QT_VERSION>=QT_VERSION_CHECK(6, 3, 0)

// Qt 6.2 has no concept of a platform-default backend: loading a backend which
// reports reachability yields the same backend the default loading picks.
inline bool QNetworkInformationLoadDefaultBackend()
{
    return QNetworkInformation::load(QNetworkInformation::Feature::Reachability);
}

// Qt 6.2 only knows the Reachability and CaptivePortal features.
inline QNetworkInformation::Features QNetworkInformationSupportedFeatures(const QNetworkInformation *networkInformation)
{
    QNetworkInformation::Features features;
    if (networkInformation->supports(QNetworkInformation::Feature::Reachability)) {
        features |= QNetworkInformation::Feature::Reachability;
    }
    if (networkInformation->supports(QNetworkInformation::Feature::CaptivePortal)) {
        features |= QNetworkInformation::Feature::CaptivePortal;
    }
    return features;
}

#endif // QT_VERSION>=QT_VERSION_CHECK(6, 3, 0)

//-----------------------------------------------------------------------------

#endif // QT_NETWORK_LIB

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

#ifdef QT_CORE_LIB

//-----------------------------------------------------------------------------

#include <QJsonValue>

//-----------------------------------------------------------------------------

#if QT_VERSION<QT_VERSION_CHECK(6, 8, 0)
inline bool operator==(const QString &lhs, const QJsonValue &rhs)
{
    return lhs == rhs.toString();
}

inline bool operator==(const QJsonValue &lhs, const QString &rhs)
{
    return lhs.toString() == rhs;
}

inline bool operator!=(const QString &lhs, const QJsonValue &rhs)
{
    return lhs != rhs.toString();
}

inline bool operator!=(const QJsonValue &lhs, const QString &rhs)
{
    return lhs.toString() != rhs;
}

// QJsonValueRef is a non-const reference to a QJsonValue inside QJsonObject/QJsonArray
// It can be implicitly converted to QJsonValue, but we need explicit operators
// to avoid ambiguity when comparing with QString
inline bool operator==(const QString &lhs, const QJsonValueRef &rhs)
{
    return lhs == rhs.toString();
}

inline bool operator==(const QJsonValueRef &lhs, const QString &rhs)
{
    return lhs.toString() == rhs;
}

inline bool operator!=(const QString &lhs, const QJsonValueRef &rhs)
{
    return lhs != rhs.toString();
}

inline bool operator!=(const QJsonValueRef &lhs, const QString &rhs)
{
    return lhs.toString() != rhs;
}
#endif

//-----------------------------------------------------------------------------

// QMap::asKeyValueRange() and QHash::asKeyValueRange() were introduced in Qt 6.4.
#if QT_VERSION>=QT_VERSION_CHECK(6, 4, 0)
template <typename Map>
inline auto asKeyValueRange(const Map &map)
{
    return map.asKeyValueRange();
}
#else
#include <QHash>
#include <QList>
#include <QMap>
#include <utility>

template <typename Key, typename T>
inline QList<std::pair<Key, T>> asKeyValueRange(const QMap<Key, T> &map)
{
    QList<std::pair<Key, T>> result;
    result.reserve(map.size());
    for (auto it = map.constBegin(); it != map.constEnd(); ++it) {
        result.append(std::make_pair(it.key(), it.value()));
    }
    return result;
}

template <typename Key, typename T>
inline QList<std::pair<Key, T>> asKeyValueRange(const QHash<Key, T> &hash)
{
    QList<std::pair<Key, T>> result;
    result.reserve(hash.size());
    for (auto it = hash.constBegin(); it != hash.constEnd(); ++it) {
        result.append(std::make_pair(it.key(), it.value()));
    }
    return result;
}
#endif

//-----------------------------------------------------------------------------

#endif // QT_CORE_LIB

//-----------------------------------------------------------------------------

#ifdef QT_QML_LIB

//-----------------------------------------------------------------------------

#include <QQmlComponent>
#include <QQmlEngine>
#include <QUrl>

//-----------------------------------------------------------------------------

#if QT_VERSION<QT_VERSION_CHECK(6, 5, 0)
namespace {
inline QUrl qmlComponentUrlFromUri(const QString &uri, const QString &typeName)
{
    // Convert uri like "com.nextcloud.desktopclient.search" to qrc path
    // like "qrc:/qt/qml/com/nextcloud/desktopclient/search/SearchWindow.qml"
    auto path = uri;
    path.replace(QLatin1Char('.'), QLatin1Char('/'));
    return QUrl(QStringLiteral("qrc:/qt/qml/") + path + u'/' + typeName + QStringLiteral(".qml"));
}
}

inline QQmlComponent *QmlComponentFromUri(QQmlEngine *engine, const QString &uri, const QString &typeName)
{
    return new QQmlComponent(engine, qmlComponentUrlFromUri(uri, typeName));
}
#else
inline QQmlComponent *QmlComponentFromUri(QQmlEngine *engine, const QString &uri, const QString &typeName)
{
    return new QQmlComponent(engine, uri, typeName);
}
#endif

//-----------------------------------------------------------------------------

#endif // QT_QML_LIB

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

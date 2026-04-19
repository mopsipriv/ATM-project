#pragma once
#include <QObject>
#include <QSerialPort>

class RfidReader : public QObject
{
    Q_OBJECT
public:
    explicit RfidReader(QObject *parent = nullptr);
    bool open(const QString &portName); // e.g. "COM3" or "/dev/ttyACM0"
    void close();
    bool isOpen() const;

signals:
    void tagScanned(const QString &tagId);
    void errorOccurred(const QString &message);

private slots:
    void onReadyRead();
    void onSerialError(QSerialPort::SerialPortError error);

private:
    QSerialPort *m_serial;
    QByteArray   m_buffer;
};
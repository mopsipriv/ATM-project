#include "rfidreader.h"
#include <QDebug>
#include <QRegularExpression>

RfidReader::RfidReader(QObject *parent) : QObject(parent), m_serial(new QSerialPort(this))
{
    // Setup
    // MOD-RFID125 in CDC/UART mode: 9600 baud, 8N1
    m_serial->setBaudRate(QSerialPort::Baud9600);
    m_serial->setDataBits(QSerialPort::Data8);
    m_serial->setParity(QSerialPort::NoParity);
    m_serial->setStopBits(QSerialPort::OneStop);
    m_serial->setFlowControl(QSerialPort::NoFlowControl);

    connect(m_serial, &QSerialPort::readyRead, this, &RfidReader::onReadyRead);
    connect(m_serial, &QSerialPort::errorOccurred, this, &RfidReader::onSerialError);
}

bool RfidReader::open(const QString &portName)
{
    m_serial->setPortName(portName);
    if (!m_serial->open(QIODevice::ReadWrite)) 
    {
        emit errorOccurred("Failed to open port: " + portName);
        return false;
    }

    // Flush any OS-level buffered data from old scans before the port was opened
    m_serial->clear();
    m_buffer.clear();

    // Set continuous scanning, one report per tag (mc00)
    m_serial->write("mc00\r\n");
    return true;
}

void RfidReader::close()
{
    if (m_serial->isOpen())
    {
        m_serial->close();
    }
}

bool RfidReader::isOpen() const
{
    return m_serial->isOpen();
}

void RfidReader::onReadyRead()
{
    QByteArray newData = m_serial->readAll();
    m_buffer += newData;
    
    qDebug() << "RFID Raw Data received:" << newData.toHex() << "String:" << newData;

    // The MOD-RFID125 in this mode sends data like: \r\n-<10_HEX_CHARS>\r\n>
    QString bufferStr = QString::fromLatin1(m_buffer);
    QRegularExpression re("-([0-9A-Fa-f]{10})");
    QRegularExpressionMatch match = re.match(bufferStr);

    if (match.hasMatch()) 
    {
        QString tagId = match.captured(1).toUpper();
        qDebug() << "Extracted Tag ID:" << tagId;
        
        // Clear the buffer and emit
        m_buffer.clear();
        emit tagScanned(tagId);
    } 
    else if (m_buffer.size() > 1024) 
    {
        // Prevent buffer from growing indefinitely
        m_buffer.clear();
    }
}

void RfidReader::onSerialError(QSerialPort::SerialPortError error)
{
    if (error != QSerialPort::NoError)
        emit errorOccurred("Serial error: " + m_serial->errorString());
}
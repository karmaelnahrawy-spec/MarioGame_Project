#include "startwindow.h"
#include <QApplication>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QTimer>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    StartWindow w;
    w.show();

    // Setup background music
    QMediaPlayer* music = new QMediaPlayer();
    QAudioOutput* audioOutput = new QAudioOutput();
    music->setAudioOutput(audioOutput);
    music->setSource(QUrl("qrc:/images/SuperMarioSong.mp3"));
    audioOutput->setVolume(1.0); // max volume

    // Loop music forever
    music->setLoops(QMediaPlayer::Infinite);

    // Debug messages
    QObject::connect(music, &QMediaPlayer::mediaStatusChanged, [](QMediaPlayer::MediaStatus status){
        if (status == QMediaPlayer::InvalidMedia)
            qDebug() << "Music failed to load!";
        else if (status == QMediaPlayer::LoadedMedia)
            qDebug() << "Music loaded successfully!";
    });

    // Play music AFTER the event loop starts
    QTimer::singleShot(0, [music](){ music->play(); });

    return a.exec();
}

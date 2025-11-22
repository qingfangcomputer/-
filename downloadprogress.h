#ifndef DOWNLOADPROGRESS_H
#define DOWNLOADPROGRESS_H

#include <QDialog>
#include <QLabel>
#include <QVBoxLayout>
#include <QProgressBar>
#include <QElapsedTimer>

class DownloadProgress : public QDialog
{
    Q_OBJECT

public:
    explicit DownloadProgress(QWidget *parent = nullptr);
    ~DownloadProgress() override;

    void setTotalFiles(int total);
    void updateProgress(int downloaded, qint64 bytesPerSecond);
    void downloadFinished();

private:
    QLabel *statusLabel;
    QLabel *speedLabel;
    QProgressBar *progressBar;
    QLabel *finishLabel;
    QElapsedTimer *elapsedTimer;
};

#endif // DOWNLOADPROGRESS_H

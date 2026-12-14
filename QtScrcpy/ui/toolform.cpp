#include <QDebug>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QHideEvent>
#include <QMessageBox>
#include <QMouseEvent>
#include <QSettings>
#include <QShowEvent>
#include <QSpinBox>

#include "iconhelper.h"
#include "toolform.h"
#include "ui_toolform.h"
#include "videoform.h"
#include "../groupcontroller/groupcontroller.h"

// 必须是宏：需要与 "/xxx" 做字符串字面量拼接
#define TOUCH_SCRIPT_SETTINGS "touchScript"

ToolForm::ToolForm(QWidget *adsorbWidget, AdsorbPositions adsorbPos) : MagneticWidget(adsorbWidget, adsorbPos), ui(new Ui::ToolForm)
{
    m_adsorbWidget = adsorbWidget;
    ui->setupUi(this);
    setWindowFlags(windowFlags() | Qt::FramelessWindowHint);
    //setWindowFlags(windowFlags() & ~Qt::WindowMinMaxButtonsHint);

    updateGroupControl();

    initStyle();
}

ToolForm::~ToolForm()
{
    delete ui;
}

void ToolForm::setSerial(const QString &serial)
{
    m_serial = serial;
    updateCameraMode();
}

bool ToolForm::isHost()
{
    return m_isHost;
}

void ToolForm::updateCameraMode()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    const bool camera = device && device->isCameraMode();

    ui->groupControlBtn->setVisible(!camera);
    ui->expandNotifyBtn->setVisible(!camera);
    ui->expandSettingsBtn->setVisible(!camera);
    ui->rotateBtn->setVisible(!camera);
    ui->touchBtn->setVisible(!camera);
    ui->openScreenBtn->setVisible(!camera);
    ui->closeScreenBtn->setVisible(!camera);
    ui->powerBtn->setVisible(!camera);
    ui->volumeUpBtn->setVisible(!camera);
    ui->volumeDownBtn->setVisible(!camera);
    ui->appSwitchBtn->setVisible(!camera);
    ui->menuBtn->setVisible(!camera);
    ui->homeBtn->setVisible(!camera);
    ui->returnBtn->setVisible(!camera);
    ui->clipboardBtn->setVisible(!camera);
    ui->recordBtn->setVisible(!camera);
    ui->replayBtn->setVisible(!camera);
    ui->touchScriptCfgBtn->setVisible(!camera);
    ui->cameraTorchBtn->setVisible(camera);
    ui->cameraZoomOutBtn->setVisible(camera);
    ui->cameraZoomInBtn->setVisible(camera);
}

void ToolForm::initStyle()
{
    IconHelper::Instance()->SetIcon(ui->fullScreenBtn, QChar(0xf0b2), 15);
    IconHelper::Instance()->SetIcon(ui->menuBtn, QChar(0xf096), 15);
    IconHelper::Instance()->SetIcon(ui->homeBtn, QChar(0xf1db), 15);
    //IconHelper::Instance()->SetIcon(ui->returnBtn, QChar(0xf104), 15);
    IconHelper::Instance()->SetIcon(ui->returnBtn, QChar(0xf053), 15);
    IconHelper::Instance()->SetIcon(ui->appSwitchBtn, QChar(0xf24d), 15);
    IconHelper::Instance()->SetIcon(ui->volumeUpBtn, QChar(0xf028), 15);
    IconHelper::Instance()->SetIcon(ui->volumeDownBtn, QChar(0xf027), 15);
    IconHelper::Instance()->SetIcon(ui->openScreenBtn, QChar(0xf06e), 15);
    IconHelper::Instance()->SetIcon(ui->closeScreenBtn, QChar(0xf070), 15);
    IconHelper::Instance()->SetIcon(ui->powerBtn, QChar(0xf011), 15);
    IconHelper::Instance()->SetIcon(ui->expandNotifyBtn, QChar(0xf103), 15);
    IconHelper::Instance()->SetIcon(ui->expandSettingsBtn, QChar(0xf013), 15);
    IconHelper::Instance()->SetIcon(ui->rotateBtn, QChar(0xf021), 15);
    IconHelper::Instance()->SetIcon(ui->screenShotBtn, QChar(0xf0c4), 15);
    IconHelper::Instance()->SetIcon(ui->touchBtn, QChar(0xf111), 15);
    IconHelper::Instance()->SetIcon(ui->groupControlBtn, QChar(0xf0c0), 15);
    IconHelper::Instance()->SetIcon(ui->clipboardBtn, QChar(0xf0c5), 15);
    IconHelper::Instance()->SetIcon(ui->recordBtn, QChar(0xf03d), 15);
    IconHelper::Instance()->SetIcon(ui->replayBtn, QChar(0xf04b), 15);
    IconHelper::Instance()->SetIcon(ui->touchScriptCfgBtn, QChar(0xf013), 15);
    IconHelper::Instance()->SetIcon(ui->cameraTorchBtn, QChar(0xf0eb), 15);
    IconHelper::Instance()->SetIcon(ui->cameraZoomOutBtn, QChar(0xf010), 15);
    IconHelper::Instance()->SetIcon(ui->cameraZoomInBtn, QChar(0xf00e), 15);
}

void ToolForm::updateGroupControl()
{
    if (m_isHost) {
        ui->groupControlBtn->setStyleSheet("color: red");
    } else {
        ui->groupControlBtn->setStyleSheet("color: green");
    }

    GroupController::instance().updateDeviceState(m_serial);
}

void ToolForm::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
#if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
        m_dragPosition = event->globalPos() - frameGeometry().topLeft();
#else
        m_dragPosition = event->globalPosition().toPoint() - frameGeometry().topLeft();
#endif
        event->accept();
    }
}

void ToolForm::mouseReleaseEvent(QMouseEvent *event)
{
    Q_UNUSED(event)
}

void ToolForm::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() & Qt::LeftButton) {
#if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
        move(event->globalPos() - m_dragPosition);
#else
        move(event->globalPosition().toPoint() - m_dragPosition);
#endif
        event->accept();
    }
}

void ToolForm::showEvent(QShowEvent *event)
{
    Q_UNUSED(event)
    qDebug() << "show event";
}

void ToolForm::hideEvent(QHideEvent *event)
{
    Q_UNUSED(event)
    qDebug() << "hide event";
}

void ToolForm::on_fullScreenBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (!device) {
        return;
    }

    dynamic_cast<VideoForm*>(parent())->switchFullScreen();
}

void ToolForm::on_returnBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (!device) {
        return;
    }
    device->postGoBack();
}

void ToolForm::on_homeBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (!device) {
        return;
    }
    device->postGoHome();
}

void ToolForm::on_menuBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (!device) {
        return;
    }
    device->postGoMenu();
}

void ToolForm::on_appSwitchBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (!device) {
        return;
    }
    device->postAppSwitch();
}

void ToolForm::on_powerBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (!device) {
        return;
    }
    device->postPower();
}

void ToolForm::on_screenShotBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (!device) {
        return;
    }
    device->screenshot();
}

void ToolForm::on_volumeUpBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (!device) {
        return;
    }
    device->postVolumeUp();
}

void ToolForm::on_volumeDownBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (!device) {
        return;
    }
    device->postVolumeDown();
}

void ToolForm::on_closeScreenBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (!device) {
        return;
    }
    device->setDisplayPower(false);
}

void ToolForm::on_expandNotifyBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (!device) {
        return;
    }
    device->expandNotificationPanel();
}

void ToolForm::on_expandSettingsBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (device) {
        device->expandSettingsPanel();
    }
}

void ToolForm::on_rotateBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (device) {
        device->rotateDevice();
    }
}

void ToolForm::on_touchBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (!device) {
        return;
    }

    m_showTouch = !m_showTouch;
    device->showTouch(m_showTouch);
}

void ToolForm::on_cameraTorchBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (!device || !device->isCameraMode()) {
        return;
    }
    m_cameraTorch = !m_cameraTorch;
    device->setCameraTorch(m_cameraTorch);
    ui->cameraTorchBtn->setStyleSheet(m_cameraTorch ? "color: #f0c419" : "");
}

void ToolForm::on_cameraZoomOutBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (device && device->isCameraMode()) {
        device->cameraZoomOut();
    }
}

void ToolForm::on_cameraZoomInBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (device && device->isCameraMode()) {
        device->cameraZoomIn();
    }
}

void ToolForm::on_groupControlBtn_clicked()
{
    m_isHost = !m_isHost;
    updateGroupControl();
}

void ToolForm::on_openScreenBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (!device) {
        return;
    }
    device->setDisplayPower(true);
}

void ToolForm::on_clipboardBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (!device) {
        return;
    }
    device->requestDeviceClipboard();
}
QSize ToolForm::videoFrameSize() const
{
    auto vf = qobject_cast<VideoForm *>(m_adsorbWidget.data());
    return vf ? vf->frameSize() : QSize();
}

qsc::TouchReplayOptions ToolForm::loadReplayOptions() const
{
    QSettings s;
    qsc::TouchReplayOptions opt;
    opt.sigmaPx = s.value(TOUCH_SCRIPT_SETTINGS "/sigma", opt.sigmaPx).toDouble();
    opt.delayFactorMin = s.value(TOUCH_SCRIPT_SETTINGS "/delayFactorMin", opt.delayFactorMin).toDouble();
    opt.delayFactorMax = s.value(TOUCH_SCRIPT_SETTINGS "/delayFactorMax", opt.delayFactorMax).toDouble();
    opt.extraDelayMaxMs = s.value(TOUCH_SCRIPT_SETTINGS "/extraDelayMaxMs", opt.extraDelayMaxMs).toInt();
    opt.seed = s.value(TOUCH_SCRIPT_SETTINGS "/seed", 0).toUInt();
    opt.repeatClicks = s.value(TOUCH_SCRIPT_SETTINGS "/repeatClicks", opt.repeatClicks).toInt();
    opt.repeatIntervalMs = s.value(TOUCH_SCRIPT_SETTINGS "/repeatIntervalMs", opt.repeatIntervalMs).toInt();
    return opt;
}

void ToolForm::saveReplayOptions(const qsc::TouchReplayOptions &options) const
{
    QSettings s;
    s.setValue(TOUCH_SCRIPT_SETTINGS "/sigma", options.sigmaPx);
    s.setValue(TOUCH_SCRIPT_SETTINGS "/delayFactorMin", options.delayFactorMin);
    s.setValue(TOUCH_SCRIPT_SETTINGS "/delayFactorMax", options.delayFactorMax);
    s.setValue(TOUCH_SCRIPT_SETTINGS "/extraDelayMaxMs", options.extraDelayMaxMs);
    s.setValue(TOUCH_SCRIPT_SETTINGS "/seed", options.seed);
    s.setValue(TOUCH_SCRIPT_SETTINGS "/repeatClicks", options.repeatClicks);
    s.setValue(TOUCH_SCRIPT_SETTINGS "/repeatIntervalMs", options.repeatIntervalMs);
}

void ToolForm::ensureStateSignalConnected()
{
    if (m_stateSignalConnected) {
        return;
    }
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (!device) {
        return;
    }
    connect(device, &qsc::IDevice::touchScriptStateChanged, this, &ToolForm::onTouchScriptStateChanged);
    m_stateSignalConnected = true;
}

void ToolForm::onTouchScriptStateChanged(bool recording, bool replaying)
{
    ui->recordBtn->setStyleSheet(recording ? "color: red" : "");
    ui->recordBtn->setToolTip(recording ? tr("stop recording") : tr("record touch script: click to start/stop"));
    ui->replayBtn->setStyleSheet(replaying ? "color: red" : "");
    ui->replayBtn->setToolTip(replaying ? tr("stop replay") : tr("replay touch script (randomized): click to play/stop"));
}

void ToolForm::on_recordBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (!device) {
        return;
    }
    ensureStateSignalConnected();

    if (device->isTouchReplaying()) {
        QMessageBox::information(this, tr("record touch script"), tr("Replay is running, stop it first."));
        return;
    }

    if (!device->isTouchRecording()) {
        const QSize frameSize = videoFrameSize();
        if (frameSize.isEmpty()) {
            QMessageBox::information(this, tr("record touch script"), tr("Video is not ready yet."));
            return;
        }
        if (!device->startTouchRecord(frameSize)) {
            QMessageBox::warning(this, tr("record touch script"), tr("Failed to start recording."));
            return;
        }
        onTouchScriptStateChanged(true, false);
    } else {
        const QString path = device->stopTouchRecord();
        onTouchScriptStateChanged(false, false);
        if (path.isEmpty()) {
            QMessageBox::information(this, tr("record touch script"), tr("No touch events were captured."));
        } else {
            QSettings().setValue(TOUCH_SCRIPT_SETTINGS "/lastFile", path);
            QMessageBox::information(this, tr("record touch script"), tr("Saved:/n%1").arg(path));
        }
    }
}

void ToolForm::on_replayBtn_clicked()
{
    auto device = qsc::IDeviceManage::getInstance().getDevice(m_serial);
    if (!device) {
        return;
    }
    ensureStateSignalConnected();

    if (device->isTouchReplaying()) {
        device->stopTouchReplay();
        onTouchScriptStateChanged(false, false);
        return;
    }
    if (device->isTouchRecording()) {
        QMessageBox::information(this, tr("replay touch script"), tr("Recording is in progress, stop it first."));
        return;
    }

    QSettings settings;
    const QString last = settings.value(TOUCH_SCRIPT_SETTINGS "/lastFile").toString();
    const QString startDir = last.isEmpty() ? QDir::homePath() : QFileInfo(last).path();
    const QString path = QFileDialog::getOpenFileName(this, tr("Select touch script"), startDir, tr("Touch script (*.json)"));
    if (path.isEmpty()) {
        return;
    }

    if (!device->replayTouchScript(path, loadReplayOptions())) {
        QMessageBox::warning(this, tr("replay touch script"), tr("Failed to start replay:/n%1").arg(path));
        return;
    }
    settings.setValue(TOUCH_SCRIPT_SETTINGS "/lastFile", path);
    onTouchScriptStateChanged(false, true);
}

void ToolForm::on_touchScriptCfgBtn_clicked()
{
    qsc::TouchReplayOptions opt = loadReplayOptions();

    QDialog dlg(this);
    dlg.setWindowTitle(tr("Random replay settings"));
    auto *form = new QFormLayout(&dlg);

    auto *sigma = new QDoubleSpinBox(&dlg);
    sigma->setRange(0.0, 200.0);
    sigma->setDecimals(1);
    sigma->setSingleStep(1.0);
    sigma->setSuffix(tr(" px"));
    sigma->setValue(opt.sigmaPx);
    sigma->setToolTip(tr("Gaussian position jitter per gesture (0 = exact position)"));

    auto *factorMin = new QDoubleSpinBox(&dlg);
    factorMin->setRange(0.1, 5.0);
    factorMin->setSingleStep(0.05);
    factorMin->setValue(opt.delayFactorMin);

    auto *factorMax = new QDoubleSpinBox(&dlg);
    factorMax->setRange(0.1, 5.0);
    factorMax->setSingleStep(0.05);
    factorMax->setValue(opt.delayFactorMax);

    auto *extra = new QSpinBox(&dlg);
    extra->setRange(0, 5000);
    extra->setSuffix(tr(" ms"));
    extra->setValue(opt.extraDelayMaxMs);
    extra->setToolTip(tr("Extra random delay added to each event interval"));

    auto *seed = new QSpinBox(&dlg);
    seed->setRange(0, 2147483647);
    seed->setValue(static_cast<int>(opt.seed));
    seed->setToolTip(tr("Random seed, 0 = different every replay"));

    auto *repeatClicks = new QSpinBox(&dlg);
    repeatClicks->setRange(0, 20);
    repeatClicks->setValue(opt.repeatClicks);
    repeatClicks->setToolTip(tr("Extra rapid clicks appended after every tap (0 = off)"));

    auto *repeatInterval = new QSpinBox(&dlg);
    repeatInterval->setRange(10, 2000);
    repeatInterval->setSuffix(tr(" ms"));
    repeatInterval->setValue(opt.repeatIntervalMs);
    repeatInterval->setToolTip(tr("Fixed interval between extra clicks (not randomized)"));

    form->addRow(tr("Position jitter (sigma)"), sigma);
    form->addRow(tr("Delay factor min"), factorMin);
    form->addRow(tr("Delay factor max"), factorMax);
    form->addRow(tr("Extra random delay"), extra);
    form->addRow(tr("Random seed (0 = random)"), seed);
    form->addRow(tr("Extra clicks per tap"), repeatClicks);
    form->addRow(tr("Extra click interval"), repeatInterval);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    connect(buttons, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    form->addRow(buttons);

    if (dlg.exec() == QDialog::Accepted) {
        opt.sigmaPx = sigma->value();
        opt.delayFactorMin = factorMin->value();
        opt.delayFactorMax = factorMax->value();
        opt.extraDelayMaxMs = extra->value();
        opt.seed = static_cast<quint32>(seed->value());
        opt.repeatClicks = repeatClicks->value();
        opt.repeatIntervalMs = repeatInterval->value();
        saveReplayOptions(opt);
    }
}

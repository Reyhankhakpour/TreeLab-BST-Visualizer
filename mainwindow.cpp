#include <QGraphicsTextItem>
#include <QPen>
#include <QBrush>
#include <QPainter>
#include <cstdlib>
#include <ctime>
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSizePolicy>
#include <QInputDialog>
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("TreeLab - BST Visualizer");

    ui->valueInput->setPlaceholderText("Enter a number...");
    ui->titleLabel->setText("TreeLab");
    ui->resultLabel->setText("Ready to explore!");

    setupLayout();
    setupStyle();

    scene = new QGraphicsScene(this);
    ui->treeView->setScene(scene);
    ui->treeView->setRenderHint(QPainter::Antialiasing);

    timer = new QTimer(this);

    connect(timer, &QTimer::timeout,
            this, &MainWindow::animateTraversal);
    connect(ui->valueInput, &QLineEdit::returnPressed,
            ui->insertButton, &QPushButton::click);

    ui->valueInput->setFocus();
    connect(minButton, &QPushButton::clicked,
            this, &MainWindow::showMinimum);

    connect(maxButton, &QPushButton::clicked,
            this, &MainWindow::showMaximum);
    connect(levelOrderButton, &QPushButton::clicked,
            this, [this](){

                startTraversal(tree.getLevelOrder());

            });
    srand(time(nullptr));

    connect(randomButton, &QPushButton::clicked,
            this, &MainWindow::generateRandom);
    connect(balanceButton, &QPushButton::clicked,
            this, &MainWindow::balanceCurrentTree);
    connect(zoomInButton, &QPushButton::clicked,
            this, &MainWindow::zoomIn);

    connect(zoomOutButton, &QPushButton::clicked,
            this, &MainWindow::zoomOut);

    connect(fitButton, &QPushButton::clicked,
            this, &MainWindow::fitTree);
    connect(saveButton, &QPushButton::clicked,
            this, &MainWindow::saveCurrentTree);

    connect(loadButton, &QPushButton::clicked,
            this, &MainWindow::loadCurrentTree);

    ui->treeView->setDragMode(QGraphicsView::ScrollHandDrag);
}
void MainWindow::startTraversal(vector<int> values)
{
    timer->stop();

    searching = false;
    traversing = true;

    traversalValues = values;
    currentIndex = 0;
    traversalOutput.clear();

    if(traversalValues.empty()){
        traversing = false;
        ui->resultLabel->setText("Tree is empty!");
        return;
    }

    ui->insertButton->setEnabled(false);
    ui->deleteButton->setEnabled(false);
    ui->clearButton->setEnabled(false);
    ui->searchButton->setEnabled(false);
    minButton->setEnabled(false);
    maxButton->setEnabled(false);
    randomButton->setEnabled(false);
    balanceButton->setEnabled(false);
    saveButton->setEnabled(false);
    loadButton->setEnabled(false);

    ui->resultLabel->setText("Traversing...");

    drawTree();

    timer->start(500);
}
void MainWindow::animateTraversal()
{
    if(currentIndex < traversalValues.size()){

        traversalOutput += QString::number(
                               traversalValues[currentIndex]
                               ) + " ";

        currentIndex++;

        ui->resultLabel->setText(traversalOutput);

        drawTree();
    }

    if(currentIndex >= traversalValues.size()){

        timer->stop();
        drawTree();

        ui->insertButton->setEnabled(true);
        ui->deleteButton->setEnabled(true);
        ui->clearButton->setEnabled(true);
        ui->searchButton->setEnabled(true);
        minButton->setEnabled(true);
        maxButton->setEnabled(true);
        randomButton->setEnabled(true);
        balanceButton->setEnabled(true);
        saveButton->setEnabled(true);
        loadButton->setEnabled(true);
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_insertButton_clicked()
{
    searching = false;
    traversing = false;
    drawTree();
    bool ok;
    int x = ui->valueInput->text().toInt(&ok);

    if(!ok){
        ui->resultLabel->setText("Enter a valid number!");
        return;
    }

    if(tree.search(x) != nullptr){
        ui->resultLabel->setText("Value already exists!");
        return;
    }

    tree.insert(x);
    drawTree();

    ui->resultLabel->setText(
        QString::number(x) + " inserted!"
        );

    ui->valueInput->clear();
    ui->valueInput->setFocus();
    updateStatistics();
}
void MainWindow::drawTree()
{
    scene->clear();
    positions.clear();

    int index = 0;

    calculatePositions(tree.getRoot(), 0, index);

    drawNode(tree.getRoot());

    scene->setSceneRect(
        scene->itemsBoundingRect().adjusted(-30, -30, 30, 30)
        );

    if(tree.getRoot() != nullptr){
        ui->treeView->fitInView(
            scene->sceneRect(),
            Qt::KeepAspectRatio
            );
    }
}
void MainWindow::drawNode(Node* p)
{
    if(p == nullptr){
        return;
    }

    int x = positions[p].x();
    int y = positions[p].y();

    // Left child
    if(p->lchild != nullptr){

        scene->addLine(
            QLineF(positions[p], positions[p->lchild]),
            QPen(QColor(178, 154, 197), 2)
            );

        drawNode(p->lchild);
    }

    // Right child
    if(p->rchild != nullptr){

        scene->addLine(
            QLineF(positions[p], positions[p->rchild]),
            QPen(QColor(178, 154, 197), 2)
            );

        drawNode(p->rchild);
    }

    // Pastel colors
    QColor colors[] = {
        QColor(201, 177, 237),
        QColor(244, 179, 203),
        QColor(184, 221, 241),
        QColor(255, 208, 176)
    };

    int level = y / 80;
    QColor color = colors[level % 4];
    if(searching || traversing){
        color = QColor(217, 212, 223);
    }

    // Search highlighting
    if(searching){

        Node* current = tree.getRoot();

        while(current != nullptr){

            if(current == p){

                if(p->data == searchValue){
                    color = QColor(139, 212, 168);
                }
                else{
                    color = QColor(255, 209, 102);
                }

                break;
            }

            if(searchValue < current->data){
                current = current->lchild;
            }
            else if(searchValue > current->data){
                current = current->rchild;
            }
            else{
                break;
            }
        }
    }

    // Traversal highlighting
    if(traversing){

        for(int i = 0; i < currentIndex; i++){

            if(p->data == traversalValues[i]){

                color = QColor(139, 212, 168);

                if(i == currentIndex - 1 && timer->isActive()){
                    color = QColor(255, 209, 102);
                }

                break;
            }
        }
    }

    // Draw circle
    scene->addEllipse(
        x-20, y-20, 40, 40,
        QPen(QColor(165, 138, 184), 2),
        QBrush(color)
        );

    // Draw number
    QGraphicsTextItem* text =
        scene->addText(QString::number(p->data));

    text->setDefaultTextColor(QColor(80, 52, 94));

    text->setPos(
        x - text->boundingRect().width()/2,
        y - text->boundingRect().height()/2
        );
}
void MainWindow::on_searchButton_clicked()
{
    bool ok;
    int x = ui->valueInput->text().toInt(&ok);

    if(!ok){
        ui->resultLabel->setText("Enter a valid number!");
        return;
    }

    searching = true;
    traversing = false;
    searchValue = x;

    if(tree.search(x) != nullptr){
        ui->resultLabel->setText(
            QString::number(x) + " Found!"
            );
    }
    else{
        ui->resultLabel->setText("Value not found!");
    }

    drawTree();
}


void MainWindow::on_deleteButton_clicked()
{
    bool ok;
    traversing = false;
    int x = ui->valueInput->text().toInt(&ok);

    if(!ok){
        ui->resultLabel->setText("Enter a valid number!");
        return;
    }

    if(tree.search(x) == nullptr){
        ui->resultLabel->setText("Value not found!");
        return;
    }

    tree.remove(x);

    searching = false;
    drawTree();

    ui->resultLabel->setText(
        QString::number(x) + " deleted!"
        );

    ui->valueInput->clear();
    updateStatistics();
}


void MainWindow::on_clearButton_clicked()
{
    tree.clear();

    searching = false;
    traversing = false;
    drawTree();

    ui->valueInput->clear();
    ui->resultLabel->setText("Tree cleared!");
    updateStatistics();
}


void MainWindow::on_postorderButton_clicked()
{
    startTraversal(tree.getPostorder());
}


void MainWindow::on_inorderButton_clicked()
{
    startTraversal(tree.getInorder());
}


void MainWindow::on_preorderButton_clicked()
{
    startTraversal(tree.getPreorder());
}
void MainWindow::setupLayout()
{
    if(ui->centralwidget->layout()){
        delete ui->centralwidget->layout();
    }

    // Remove fixed sizes inherited from Qt Designer.
    QWidget* widgets[] = {
        ui->titleLabel, ui->valueInput, ui->insertButton,
        ui->searchButton, ui->deleteButton, ui->clearButton,
        ui->treeView, ui->inorderButton, ui->preorderButton,
        ui->postorderButton, ui->resultLabel
    };

    for(QWidget* widget : widgets){
        widget->setMinimumSize(0, 0);
        widget->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
        widget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    }

    ui->centralwidget->setMinimumSize(0, 0);
    ui->centralwidget->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);

    QVBoxLayout* mainLayout =
        new QVBoxLayout(ui->centralwidget);

    mainLayout->setContentsMargins(20, 15, 20, 15);
    mainLayout->setSpacing(10);

    ui->titleLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    mainLayout->addWidget(ui->titleLabel);
    QHBoxLayout* statsLayout = new QHBoxLayout;
    statsLayout->setSpacing(12);

    nodesLabel = new QLabel("Total Nodes: 0");
    heightLabel = new QLabel("Height: 0");
    leavesLabel = new QLabel("Leaf Nodes: 0");
    balanceLabel = new QLabel("Balanced: Yes");

    statsLayout->addWidget(nodesLabel);
    statsLayout->addWidget(heightLabel);
    statsLayout->addWidget(leavesLabel);
    statsLayout->addWidget(balanceLabel);

    mainLayout->addLayout(statsLayout);


    QHBoxLayout* operations = new QHBoxLayout;

    operations->setSpacing(12);
    operations->addWidget(ui->valueInput, 2);
    operations->addWidget(ui->insertButton, 1);
    operations->addWidget(ui->searchButton, 1);
    operations->addWidget(ui->deleteButton, 1);
    operations->addWidget(ui->clearButton, 1);

    mainLayout->addLayout(operations);
    QHBoxLayout* extraOperations = new QHBoxLayout;

    extraOperations->setSpacing(12);

    minButton = new QPushButton("Find Min");
    maxButton = new QPushButton("Find Max");

    extraOperations->addWidget(minButton);
    extraOperations->addWidget(maxButton);

    randomButton = new QPushButton("Random Tree");
    extraOperations->addWidget(randomButton);
    balanceButton = new QPushButton("Balance Tree");

    extraOperations->addWidget(balanceButton);
    mainLayout->addLayout(extraOperations);
    QHBoxLayout* zoomLayout = new QHBoxLayout;

    zoomInButton = new QPushButton("+ Zoom In");
    zoomOutButton = new QPushButton("- Zoom Out");
    fitButton = new QPushButton("Fit Tree");
    saveButton = new QPushButton("Save Tree");
    loadButton = new QPushButton("Load Tree");

    zoomLayout->addWidget(saveButton);
    zoomLayout->addWidget(loadButton);

    zoomLayout->addStretch();

    zoomLayout->addWidget(zoomOutButton);
    zoomLayout->addWidget(fitButton);
    zoomLayout->addWidget(zoomInButton);

    mainLayout->addLayout(zoomLayout);

    ui->treeView->setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Expanding
        );

    ui->treeView->setMinimumSize(0, 150);
    ui->treeView->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);

    mainLayout->addWidget(ui->treeView, 1);

    QHBoxLayout* traversals = new QHBoxLayout;

    traversals->setSpacing(12);
    traversals->addWidget(ui->inorderButton);
    traversals->addWidget(ui->preorderButton);
    traversals->addWidget(ui->postorderButton);
    levelOrderButton = new QPushButton("Level Order");

    traversals->addWidget(levelOrderButton);

    mainLayout->addLayout(traversals);

    ui->resultLabel->setMinimumHeight(40);
    ui->resultLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    ui->resultLabel->setWordWrap(true);

    mainLayout->addWidget(ui->resultLabel);

    setMinimumSize(850, 650);
    resize(1100, 750);
}
void MainWindow::setupStyle()
{
    setStyleSheet(R"(

        QMainWindow, QWidget#centralwidget {
            background-color: #e9dff2;
        }

        QLabel {
            color: #50345e;
            font-family: "Segoe UI";
            font-size: 14px;
        }

        QLabel#titleLabel {
            font-size: 28px;
            font-weight: bold;
            padding: 8px;
        }

        QLineEdit {
            background-color: #f5e7f4;
            color: #50345e;
            border: 2px solid #cdb3dd;
            border-radius: 12px;
            padding: 8px;
            font-size: 16px;
        }

        QLineEdit:focus {
            border: 2px solid #a47bc7;
        }

        QPushButton {
            border: 2px solid transparent;
            border-radius: 12px;
            padding: 8px;
            font-size: 14px;
            font-weight: bold;
        }

        QPushButton#insertButton {
            background-color: #c9b1ed;
            color: #593c83;
        }

        QPushButton#searchButton {
            background-color: #ffe19a;
            color: #81601b;
        }

        QPushButton#deleteButton {
            background-color: #f4b3cb;
            color: #963c61;
        }

        QPushButton#clearButton {
            background-color: #b8ddf1;
            color: #356780;
        }

        QPushButton#inorderButton {
            background-color: #bde4cf;
            color: #37694d;
        }

        QPushButton#preorderButton {
            background-color: #ffe19a;
            color: #81601b;
        }

        QPushButton#postorderButton {
            background-color: #f4b3cb;
            color: #963c61;
        }

        QPushButton:hover {
            border: 2px solid #9473b0;
        }

        QPushButton:pressed {
            border: 2px solid #50345e;
        }

        QPushButton#insertButton:disabled,
        QPushButton#searchButton:disabled,
        QPushButton#deleteButton:disabled,
        QPushButton#clearButton:disabled {
            background-color: #dcd4e3;
            color: #a59bab;
        }

        QGraphicsView {
            background-color: #f2e7f5;
            border: 2px solid #d7c2e2;
            border-radius: 16px;
        }

        QLabel#resultLabel {
            background-color: #dfeddf;
            color: #37694d;
            border: 1px solid #bde4cf;
            border-radius: 12px;
            padding: 8px;
            font-size: 16px;
        }


    )");
    levelOrderButton->setStyleSheet(
        "background-color: #b8ddf1;"
        "color: #356780;"
        );
    minButton->setStyleSheet(
        "background-color: #bde4cf;"
        "color: #37694d;"
        );

    maxButton->setStyleSheet(
        "background-color: #ffd0b0;"
        "color: #925c39;"
        );
    randomButton->setStyleSheet(
        "background-color: #d8c4ef;"
        "color: #654b7c;"
        );
    balanceButton->setStyleSheet(
        "background-color: #bde4cf;"
        "color: #37694d;"
        );

    // Statistics cards

    nodesLabel->setStyleSheet(
        "background-color: #c9b1ed;"
        "border-radius: 12px;"
        "padding: 10px;"
        "font-size: 16px;"
        "font-weight: bold;"
        );

    heightLabel->setStyleSheet(
        "background-color: #f4b3cb;"
        "border-radius: 12px;"
        "padding: 10px;"
        "font-size: 16px;"
        "font-weight: bold;"
        );

    leavesLabel->setStyleSheet(
        "background-color: #ffe19a;"
        "border-radius: 12px;"
        "padding: 10px;"
        "font-size: 16px;"
        "font-weight: bold;"
        );

    balanceLabel->setStyleSheet(
        "background-color: #bde4cf;"
        "border-radius: 12px;"
        "padding: 10px;"
        "font-size: 16px;"
        "font-weight: bold;"
        );
    zoomInButton->setStyleSheet(
        "background-color: #c9b1ed;"
        "color: #593c83;"
        );

    zoomOutButton->setStyleSheet(
        "background-color: #c9b1ed;"
        "color: #593c83;"
        );

    fitButton->setStyleSheet(
        "background-color: #b8ddf1;"
        "color: #356780;"
        );
    saveButton->setStyleSheet(
        "background-color: #bde4cf;"
        "color: #37694d;"
        );

    loadButton->setStyleSheet(
        "background-color: #ffd0b0;"
        "color: #895a39;"
        );

    nodesLabel->setAlignment(Qt::AlignCenter);
    heightLabel->setAlignment(Qt::AlignCenter);
    leavesLabel->setAlignment(Qt::AlignCenter);
    balanceLabel->setAlignment(Qt::AlignCenter);

}
void MainWindow::calculatePositions(Node* p, int level, int& index)
{
    if(p == nullptr){
        return;
    }

    calculatePositions(p->lchild, level + 1, index);

    positions[p] = QPointF(index * 70, level * 80);

    index++;

    calculatePositions(p->rchild, level + 1, index);
}
void MainWindow::updateStatistics()
{
    nodesLabel->setText(
        "Total Nodes: " + QString::number(tree.countNodes())
        );

    heightLabel->setText(
        "Height: " + QString::number(tree.height())
        );

    leavesLabel->setText(
        "Leaf Nodes: " + QString::number(tree.countLeaves())
        );

    if(tree.isBalanced()){
        balanceLabel->setText("Balanced: Yes");
    }
    else{
        balanceLabel->setText("Balanced: No");
    }
}
void MainWindow::showMinimum()
{
    if(tree.getRoot() == nullptr){
        ui->resultLabel->setText("Tree is empty!");
        return;
    }

    Node* p = tree.findMin();

    searching = true;
    traversing = false;

    searchValue = p->data;

    drawTree();

    ui->resultLabel->setText(
        "Minimum value: " + QString::number(p->data)
        );
}
void MainWindow::showMaximum()
{
    if(tree.getRoot() == nullptr){
        ui->resultLabel->setText("Tree is empty!");
        return;
    }

    Node* p = tree.findMax();

    searching = true;
    traversing = false;

    searchValue = p->data;

    drawTree();

    ui->resultLabel->setText(
        "Maximum value: " + QString::number(p->data)
        );
}
void MainWindow::generateRandom(){

    bool ok;

    int n = QInputDialog::getInt(
        this,
        "Random Tree",
        "Number of nodes:",
        10, 1, 100, 1, &ok
        );

    if(!ok){
        return;
    }

    tree.generateRandomTree(n);

    searching = false;
    traversing = false;

    drawTree();
    updateStatistics();

    ui->resultLabel->setText(
        "Random tree generated successfully!"
        );
}
void MainWindow::balanceCurrentTree(){

    if(tree.getRoot() == nullptr){
        ui->resultLabel->setText("Tree is empty!");
        return;
    }

    int oldHeight = tree.height();

    tree.balanceTree();

    searching = false;
    traversing = false;

    drawTree();
    updateStatistics();

    ui->resultLabel->setText(
        "Tree balanced! Height: " +
        QString::number(oldHeight) + " -> " +
        QString::number(tree.height())
        );
}
void MainWindow::zoomIn(){

    ui->treeView->scale(1.2, 1.2);
}

void MainWindow::zoomOut(){

    ui->treeView->scale(1.0 / 1.2, 1.0 / 1.2);
}

void MainWindow::fitTree(){

    if(tree.getRoot() != nullptr){

        ui->treeView->fitInView(
            scene->sceneRect(),
            Qt::KeepAspectRatio
            );
    }
}
void MainWindow::saveCurrentTree(){

    if(tree.getRoot() == nullptr){
        ui->resultLabel->setText("Tree is empty!");
        return;
    }

    QString filename = QFileDialog::getSaveFileName(
        this,
        "Save Tree",
        "my_tree.txt",
        "Text Files (*.txt)"
        );

    if(filename.isEmpty()){
        return;
    }

    if(tree.saveTree(filename.toStdString())){
        ui->resultLabel->setText(
            "Tree saved successfully!"
            );
    }
    else{
        ui->resultLabel->setText(
            "Failed to save tree!"
            );
    }
}
void MainWindow::loadCurrentTree(){

    QString filename = QFileDialog::getOpenFileName(
        this,
        "Load Tree",
        "",
        "Text Files (*.txt)"
        );

    if(filename.isEmpty()){
        return;
    }

    if(tree.loadTree(filename.toStdString())){

        searching = false;
        traversing = false;

        drawTree();
        updateStatistics();

        ui->resultLabel->setText(
            "Tree loaded successfully!"
            );
    }
    else{
        ui->resultLabel->setText(
            "Failed to load tree!"
            );
    }
}


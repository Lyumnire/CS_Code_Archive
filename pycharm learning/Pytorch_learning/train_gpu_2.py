import torchvision
from torch.utils.tensorboard import SummaryWriter
from model import *
from torch.utils.data import DataLoader
import time #计时


device = torch.device("cuda:0" if torch.cuda.is_available() else "cpu")
print(device)
#准备数据集
train_data = torchvision.datasets.CIFAR10(root='./dataset', train=True, download=True, transform=torchvision.transforms.ToTensor())
test_data = torchvision.datasets.CIFAR10(root='./dataset', train=False, download=True, transform=torchvision.transforms.ToTensor())

#获得数据集长度
train_data_size = len(train_data)
test_data_size = len(test_data)
print("训练数据集的长度为：{}".format(train_data_size))
print("测试数据集的长度为：{}".format(test_data_size))

#利用dataloader来加载数据集
train_dataloader = DataLoader(train_data, batch_size=64)
test_dataloader = DataLoader(test_data, batch_size=64)

#创建网络模型
lyumni = Lyumni()
lyumni.to(device)

#创建损失函数
loss_fn = nn.CrossEntropyLoss()
loss_fn.to(device)
#优化器
learning_rate = 1e-2 #学习速率:0.001
optimizer = torch.optim.SGD(lyumni.parameters(), lr=learning_rate)

#设置训练网络的参数
#记录训练的次数
total_train_step = 0
#记录测试的次数
total_test_step = 0
#训练的轮数
epoch = 25

#添加tensorboard
writer = SummaryWriter("./logs_train")
start_time = time.time()
for i in range(epoch):
    print("----------第{}轮训练开始----------".format(i+1))

    #训练步骤开始
    lyumni.train()
    for data in train_dataloader:
        imgs, targets = data
        imgs = imgs.to(device)
        targets = targets.to(device)
        outputs = lyumni(imgs)
        loss = loss_fn(outputs, targets)

        #优化器优化模型
        optimizer.zero_grad() #梯度清零
        loss.backward() #反向传播
        optimizer.step() #优化器

        total_train_step += 1
        if total_train_step % 100 == 0:
            end_time = time.time()
            print(end_time - start_time)
            print("训练次数：{}，Loss：{}".format(total_train_step,loss.item()))
            writer.add_scalar("train_loss", loss.item(), total_train_step)

    #测试步骤开始
    lyumni.eval()
    tot_test_loss = 0
    total_accuracy = 0
    with torch.no_grad(): #去掉梯度
        for data in test_dataloader:
            imgs, targets = data
            imgs = imgs.to(device)
            targets = targets.to(device)
            outputs = lyumni(imgs)
            loss = loss_fn(outputs, targets)
            tot_test_loss += loss.item()
            accuracy = (outputs.argmax(1) == targets ).sum()
            total_accuracy += accuracy.item()
    print("整体测试集上的Loss：{}".format(tot_test_loss))
    print("整体测试集上的正确率：{}".format(total_accuracy/test_data_size))
    writer.add_scalar("test_loss", tot_test_loss, total_test_step)
    writer.add_scalar("test_accuracy", total_accuracy/test_data_size, total_test_step)
    total_test_step += 1

    #保存模型
    torch.save(lyumni,"./lyumni_{}.pth".format(i))
    #torch.save(lyumni.state_dict(),"lyumni_{}.pth".format(i)) 保存模型方法二
    print("模型已保存")

writer.close()
import torch
from torch import nn
from torch.nn import MaxPool2d, Conv2d, Linear, Flatten
from torch.utils.tensorboard import SummaryWriter


class Lyumni(nn.Module):
    def __init__(self):
        super(Lyumni,self).__init__()
        # self.conv1 = Conv2d(in_channels=3, out_channels=32, kernel_size=5,padding=2)
        # self.maxpool = nn.MaxPool2d(kernel_size=2)
        # self.conv2 = Conv2d(in_channels=32, out_channels=32, kernel_size=5,padding=2)
        # self.maxpool2 = MaxPool2d(kernel_size=2)
        # self.conv3 = Conv2d(in_channels=32, out_channels=64, kernel_size=5,padding=2)
        # self.maxpool3 = MaxPool2d(kernel_size=2)
        # self.flatten = nn.Flatten() #多维数据展平
        # self.linear1 = nn.Linear(in_features=1024, out_features=64) #线性层
        # self.linear2 = nn.Linear(in_features=64, out_features=10)

        self.model1 = nn.Sequential(
            Conv2d(in_channels=3, out_channels=32, kernel_size=5,padding=2),
            MaxPool2d(2),
            Conv2d(in_channels=32, out_channels=32, kernel_size=5,padding=2),
            MaxPool2d(2),
            Conv2d(in_channels=32, out_channels=64, kernel_size=5,padding=2),
            MaxPool2d(2),
            Flatten(),
            Linear(in_features=1024, out_features=64),
            Linear(in_features=64, out_features=10)
        )

    def forward(self, x):
        # x = self.conv1(x)
        # x = self.maxpool(x)
        # x = self.conv2(x)
        # x = self.maxpool2(x)
        # x = self.conv3(x)
        # x = self.maxpool3(x)
        # x = self.flatten(x)
        # x = self.linear1(x)
        # x = self.linear2(x)
        x = self.model1(x)

        return x

lyumni = Lyumni()
print(lyumni)
input = torch.ones((64,3,32,32))
output = lyumni(input)
print(output.shape)

writer = SummaryWriter("logs")
writer.add_graph(lyumni, input)
writer.close()

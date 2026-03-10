#搭建神经网络
import torch
from torch import nn
from torch.nn import Conv2d, MaxPool2d, Flatten, Linear


class Lyumni(nn.Module):
    def __init__(self):
        super(Lyumni,self).__init__()

        self.model1 = nn.Sequential(
            Conv2d(in_channels=3, out_channels=32, kernel_size=5,padding=2),
            MaxPool2d(2),
            Conv2d(in_channels=32, out_channels=32, kernel_size=5,padding=2),
            MaxPool2d(2),
            Conv2d(in_channels=32, out_channels=64, kernel_size=5,padding=2),
            MaxPool2d(2),
            Flatten(), #展平
            Linear(in_features=1024, out_features=64),
            Linear(in_features=64, out_features=10)
        )

    def forward(self, x):

        x = self.model1(x)

        return x

if __name__ == '__main__':
    lyumni = Lyumni()
    input = torch.ones((64,3,32,32))
    output = lyumni(input)
    print(output.shape)
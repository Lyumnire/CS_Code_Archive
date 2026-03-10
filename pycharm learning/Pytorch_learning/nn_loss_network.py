import torch
import torchvision
from mpmath.identification import transforms
from torch import nn
from torch.nn import MaxPool2d, Conv2d, Linear, Flatten
from torch.utils.data import DataLoader
from torch.utils.tensorboard import SummaryWriter



dataset = torchvision.datasets.CIFAR10(root='./dataset', train = False, download = True, transform=torchvision.transforms.ToTensor())
dataloader = DataLoader(dataset, batch_size=1, shuffle=True)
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
            Flatten(),
            Linear(in_features=1024, out_features=64),
            Linear(in_features=64, out_features=10)
        )

    def forward(self, x):

        x = self.model1(x)

        return x
loss = nn.CrossEntropyLoss()
lyumni = Lyumni()
for data in dataloader:
    imgs, targets = data
    outputs = lyumni(imgs)
    result_loss = loss(outputs, targets)
    result_loss.backward()


    print(result_loss)
# writer = SummaryWriter("logs")
# writer.add_graph(lyumni, input)
# writer.close()

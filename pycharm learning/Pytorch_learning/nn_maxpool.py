import torch
import torchvision.datasets
from torch import nn
from torch.utils.data import DataLoader
from torch.utils.tensorboard import SummaryWriter

from Transforms import writer

dataset = torchvision.datasets.CIFAR10("./dataset",train=False,download=True,transform=torchvision.transforms.ToTensor())
dataloader = DataLoader(dataset=dataset,batch_size=64)
input = torch.tensor([[1,2,0,3,1],
                      [0,1,2,3,1],
                      [1,2,1,0,0],
                      [5,2,3,1,1],
                      [2,1,0,1,1]] , dtype=torch.float32)

input = torch.reshape(input,(1,5,5))
print(input.shape)

class Lyumni(nn.Module):
    def __init__(self):
        super(Lyumni, self).__init__()
        self.maxpool1 = nn.MaxPool2d(kernel_size=3, ceil_mode=False)

    def forward(self, x):
        output = self.maxpool1(x)
        return output


lyumni = Lyumni()

SummaryWriter(log_dir="logs")
step = 0
for data in dataloader:
    imgs , targets = data
    writer.add_images("input", imgs, step)
    output = lyumni(imgs)
    writer.add_images("output", output, step)
    step += 1

writer.close()
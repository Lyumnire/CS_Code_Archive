import torch
import torchvision.datasets
from torch.nn import Linear
from torch.utils.data import DataLoader

dataset = torchvision.datasets.CIFAR10("./dataset",train = False , transform = torchvision.transforms.ToTensor())
dataloader = DataLoader(dataset,batch_size = 64)

class Lyumni(torch.nn.Module):
    def __init__(self):
        super(Lyumni, self).__init__()
        self.linear1 = Linear(196608,10) #线性层：通过函数kx+b把infeatures张图片划归到outfeatures个类中


    def forward(self, x):
        output = self.linear1(x)
        return output
lyumni = Lyumni()

for data in dataloader:
    imgs , targets = data
    print(imgs.shape)
    #output = torch.reshape(imgs,(1,1,1,-1))

    output = torch.flatten(imgs) #把多维数据变为一维
    print(output.shape)
    output = lyumni(output)

    print(output.shape)

import torch
import torchvision
from torch.nn import ReLU, Sigmoid
from torch.utils.tensorboard import SummaryWriter

input = torch.tensor([[1,-0.5],
                      [-1,3]])

input = torch.reshape(input,(-1,1,2,2))
print(input.shape)


dataset = torchvision.datasets.CIFAR10(root='./dataset',train=False,transform=torchvision.transforms.ToTensor())
dataloader = torch.utils.data.DataLoader(dataset,batch_size=64,shuffle=True)
class Lyumni(torch.nn.Module):
    def __init__(self):
        super(Lyumni, self).__init__()
        self.relu1 = ReLU()
        self.sigmoid = Sigmoid()


    def forward(self, x):
        output = self.sigmoid(x)
        return output


lyumni = Lyumni()

step = 0
writer = SummaryWriter(log_dir="logs")
for data in dataloader:
    imgs , targets = data
    writer.add_images("input",imgs,global_step=step)
    output = lyumni(imgs)
    writer.add_images("output",output,step)
    step += 1

writer.close()



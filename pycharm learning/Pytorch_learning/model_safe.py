import torch
import torchvision
from torch import nn

vgg16 = torchvision.models.vgg16(pretrained=False)

#保存方式1,保存模型结构+模型参数
torch.save(vgg16,"vgg16_method1.pth")

#保存方式2，仅保存模型参数（推荐）

torch.save(vgg16.state_dict(),"vgg16_method2.pth")

#陷阱
class Lyumni(torch.nn.Module):
    def __init__(self):
        super(Lyumni, self).__init__()
        self.conv1 = nn.Conv2d(3,64,kernel_size=3)

    def forward(self, x):
        x = self.conv1(x)
        return x
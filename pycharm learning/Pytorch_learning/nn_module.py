import torch
from torch import nn


class Lyumni(nn.Module):
    def __init__(self) :
        super().__init__()

    def forward(self, input):
        output = input+1
        return output


Lyumni = Lyumni()
x = torch.tensor(1.0)
output = Lyumni(x)

print(output)
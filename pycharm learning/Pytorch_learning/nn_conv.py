import torch
import torch.nn.functional as F
input = torch.tensor([[1 , 2 , 0 , 3 , 1],
                      [0 , 1,  2 , 3 , 1],
                      [1 , 2 , 1 , 0 , 0],
                      [5 , 2 , 3 , 1 , 1],
                      [2 , 1 , 0 , 1 , 1]])

kernel = torch.tensor([[1 , 2 , 1],
                       [0 , 1 , 0],
                       [2 , 1 , 0]])

input = torch.reshape(input, (1 , 1 , 5, 5)) #(变换名 ，（channel通道数 ， batch_size一次抓取几个数据 ， 长 ， 宽） ）
kernel = torch.reshape(kernel, (1 , 1 , 3 , 3))

print(input.shape)
print(kernel.shape)

output = F.conv2d(input, kernel , stride = 1) #stride：卷积核每次前进格数

print(output)

output2 = F.conv2d(input, kernel , stride = 2)
print(output2)

output3 = F.conv2d(input, kernel , stride = 1 , padding = 1) #padding:在输入图像周围填充几圈0 ，保持卷积后输出和输入图像尺寸相同
print(output3)
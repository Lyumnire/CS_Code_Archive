import torchvision
from PIL import Image
from model import *

image_path = "./data/dog.jpg"
image = Image.open(image_path)
print(image)
#image = image.convert('RGB')
transform = torchvision.transforms.Compose([torchvision.transforms.Resize((32,32)),torchvision.transforms.ToTensor()])

image = transform(image)
print(image)

device = torch.device("cuda" if torch.cuda.is_available() else "cpu")
print(f"将使用设备: {device}")
model = torch.load("./lyumni_0.pth",weights_only=False)
model.to(device)
model.eval()

image = image.to(device)
image = image.unsqueeze(0)
print(model)

with torch.no_grad():
    output = model(image)
print(output)

print(output.argmax(1))
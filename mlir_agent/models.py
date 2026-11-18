"""Small, static encoder expressed in basic tensor operations."""
import math
import torch
from torch import nn


class TransformerEncoder(nn.Module):
    def __init__(self, hidden=128, heads=4, intermediate=512):
        super().__init__()
        if hidden % heads:
            raise ValueError('hidden must be divisible by heads')
        self.heads = heads
        self.head_dim = hidden // heads
        self.norm1 = nn.LayerNorm(hidden)
        self.norm2 = nn.LayerNorm(hidden)
        self.q = nn.Linear(hidden, hidden)
        self.k = nn.Linear(hidden, hidden)
        self.v = nn.Linear(hidden, hidden)
        self.proj = nn.Linear(hidden, hidden)
        self.fc1 = nn.Linear(hidden, intermediate)
        self.fc2 = nn.Linear(intermediate, hidden)

    def forward(self, x):
        b, s, h = x.shape
        z = self.norm1(x)
        q = self.q(z).reshape(b, s, self.heads, self.head_dim).transpose(1, 2)
        k = self.k(z).reshape(b, s, self.heads, self.head_dim).transpose(1, 2)
        v = self.v(z).reshape(b, s, self.heads, self.head_dim).transpose(1, 2)
        scores = torch.matmul(q, k.transpose(-2, -1)) / math.sqrt(self.head_dim)
        weights = torch.softmax(scores, dim=-1)
        attn = torch.matmul(weights, v).transpose(1, 2).reshape(b, s, h)
        x = x + self.proj(attn)
        return x + self.fc2(torch.nn.functional.gelu(self.fc1(self.norm2(x))))

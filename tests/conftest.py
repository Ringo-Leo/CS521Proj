import pytest
import torch

from mlir_agent.frontend import export_to_mlir
from mlir_agent.models import TransformerEncoder


@pytest.fixture(scope="session")
def baseline(tmp_path_factory):
    torch.manual_seed(0)
    torch.set_num_threads(1)
    return export_to_mlir(TransformerEncoder().eval(), (torch.randn(1, 32, 128),),
                          tmp_path_factory.mktemp("frontend"))

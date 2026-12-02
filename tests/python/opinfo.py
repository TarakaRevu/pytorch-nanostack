from dataclasses import dataclass
from typing import Callable, Iterable
import torch

TOLERANCES: dict[tuple[torch.dtype, str], tuple[float, float]] = {
    (torch.float64, "cpu"): (1e-12, 1e-12),
    (torch.float32, "cpu"): (1e-5, 1e-5),
    (torch.float16, "cpu"): (1e-2, 1e-3),
    (torch.bfloat16, "cpu"): (1.6e-2, 1e-2),
    (torch.float32, "cuda"): (1e-4, 1e-5),
    (torch.int64, "cpu"): (0, 0),
    (torch.int32, "cpu"): (0, 0),
    (torch.bool, "cpu"): (0, 0),

}

def get_tolerances(dtype: torch.dtype, device: str = "cpu") -> tuple[float, float]:
    return TOLERANCES.get((dtype, device),(1e-5, 1e-5))



# 2. SampleInput: holds args/kwargs for one test case
@dataclass
class SampleInput:
    args: tuple
    kwargs: dict | None = None

# 3. OpInfo: declarative metadata for ONE operator
@dataclass
class OpInfo:
    name: str
    op: Callable          # nanostack function
    ref: Callable         # torch reference function
    dtypes: tuple[torch.dtype, ...]
    sample_inputs_fn: Callable[[torch.dtype, str], Iterable[SampleInput]]
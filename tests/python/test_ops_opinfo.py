import pytest
import torch
import nanostack
from opinfo import OpInfo, SampleInput, get_tolerances

def sample_sum_buffer(dtype: torch.dtype, device: str):
    for shape in [(0,), (1,), (16,), (32, 64)]:
        x = torch.randn(shape, dtype=dtype, device=device)
        yield SampleInput(args=(x,))

OP_DB = [
    OpInfo(
        name="sum_buffer",
        op=lambda x: torch.tensor(nanostack.sum_buffer(x), dtype=torch.float64),
        ref=lambda x: x.to(torch.float64).sum(),
        dtypes=(torch.float32,),
        sample_inputs_fn=sample_sum_buffer,
    ),
]

@pytest.mark.parametrize("opinfo", OP_DB, ids=lambda o: o.name)
def test_op_parity(opinfo: OpInfo) -> None:
    for dtype in opinfo.dtypes:
        rtol, atol = get_tolerances(dtype, device="cpu")
        for sample in opinfo.sample_inputs_fn(dtype, "cpu"):
            kwargs = sample.kwargs or {}
            got = opinfo.op(*sample.args, **kwargs)
            expected = opinfo.ref(*sample.args, **kwargs)
            torch.testing.assert_close(got, expected, rtol=rtol, atol=atol)

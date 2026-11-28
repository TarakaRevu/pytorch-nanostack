import pytest
import torch

import nanostack


@pytest.mark.parametrize("shape", [(0,), (1,), (16,), (32, 64), (4, 8, 16)])
def test_sum_buffer_matches_torch(shape: tuple[int, ...]) -> None:
    torch.manual_seed(42)
    x = torch.randn(shape, dtype=torch.float32)

    got = torch.tensor(nanostack.sum_buffer(x), dtype=torch.float64)
    expected = x.to(torch.float64).sum()

    torch.testing.assert_close(got, expected)


def test_sum_buffer_rejects_non_contiguous() -> None:
    x = torch.randn(10, dtype=torch.float32)[::2]
    with pytest.raises(TypeError):
        nanostack.sum_buffer(x)


def test_sum_buffer_rejects_wrong_dtype() -> None:
    x = torch.randn(10, dtype=torch.float64)
    with pytest.raises(TypeError):
        nanostack.sum_buffer(x)

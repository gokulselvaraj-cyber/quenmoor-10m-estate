"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_tariff_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project tariff archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_tariff_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project tariff posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_tariff_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_tariff_by_peril_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_tariff_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project tariff reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



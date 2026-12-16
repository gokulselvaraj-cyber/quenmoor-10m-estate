"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_voyage_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage voyage screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_voyage_by_deductible_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_voyage_by_deductible_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_voyage_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage voyage reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_voyage_by_deductible_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_inspection_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore inspection posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_offshore_inspection_by_status_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_inspection_by_status_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_inspection_by_status_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_inspection_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore inspection enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



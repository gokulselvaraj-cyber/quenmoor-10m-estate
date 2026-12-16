"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_storage_coverage_by_voyage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_coverage_by_voyage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_coverage_by_voyage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_coverage_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage coverage posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_coverage_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage coverage approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_coverage_by_treaty_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



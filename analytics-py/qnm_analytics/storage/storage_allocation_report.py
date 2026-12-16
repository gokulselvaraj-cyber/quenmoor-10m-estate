"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_storage_allocation_by_updated_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_allocation_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage allocation archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_allocation_by_gross_weight_kg(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_allocation_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage allocation flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_storage_allocation_by_updated_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_allocation_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage allocation flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_allocation_by_gross_weight_kg_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_allocation_by_gross_weight_kg_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_allocation_by_gross_weight_kg_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



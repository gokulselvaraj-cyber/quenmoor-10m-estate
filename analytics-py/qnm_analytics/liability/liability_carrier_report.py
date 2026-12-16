"""report.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_liability_carrier_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_carrier_by_effective_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_carrier_by_rate_pct(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_carrier_by_effective_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_carrier_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability carrier reports on once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_liability_carrier_by_rate_pct_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_carrier_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_carrier_by_liability_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_carrier_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability carrier loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_carrier_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability carrier validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



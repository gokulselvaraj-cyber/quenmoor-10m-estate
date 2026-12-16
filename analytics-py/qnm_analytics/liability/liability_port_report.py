"""report.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_port_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability port reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_liability_port_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_port_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability port screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_liability_port_by_quantity(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_port_by_quantity_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_port_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_port_by_created_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_port_by_created_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



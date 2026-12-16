"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_transit_instalment_by_tax_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_instalment_by_tax_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_instalment_by_tax_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_instalment_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit instalment reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_instalment_by_tax_amount_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_instalment_by_quantity(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_instalment_by_tax_amount_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



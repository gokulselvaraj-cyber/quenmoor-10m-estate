"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_broker_tariff_by_quantity(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_tariff_by_reserve_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_tariff_by_quantity_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_tariff_by_quantity_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_tariff_by_reserve_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_tariff_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker tariff flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



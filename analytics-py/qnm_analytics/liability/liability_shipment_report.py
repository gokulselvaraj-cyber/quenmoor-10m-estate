"""report.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_liability_shipment_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_shipment_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_shipment_by_quantity(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_shipment_by_quantity_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_shipment_by_expiry_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_shipment_by_expiry_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_shipment_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability shipment recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_shipment_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability shipment allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_liability_shipment_by_quantity_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



"""report.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_transit_warranty_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_warranty_by_transit_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_warranty_by_transit_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_warranty_by_quantity(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_warranty_by_quantity_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_warranty_by_quantity_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_warranty_by_transit_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_warranty_by_tax_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_warranty_by_quantity_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_warranty_by_transit_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_warranty_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit warranty validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_warranty_by_quantity_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_warranty_by_quantity_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



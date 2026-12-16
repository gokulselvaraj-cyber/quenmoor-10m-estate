"""report.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_transit_reconciliation_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_reconciliation_by_transit_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_reconciliation_by_contact_email(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_reconciliation_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit reconciliation screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_reconciliation_by_contact_email_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_reconciliation_by_contact_email_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



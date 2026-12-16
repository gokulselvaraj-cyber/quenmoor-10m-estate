"""report.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_inland_reconciliation_by_inland_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_reconciliation_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland reconciliation screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_reconciliation_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland reconciliation extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_reconciliation_by_reserve_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_reconciliation_by_contact_email(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_reconciliation_by_contact_email_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_reconciliation_by_contact_email_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_reconciliation_by_inland_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



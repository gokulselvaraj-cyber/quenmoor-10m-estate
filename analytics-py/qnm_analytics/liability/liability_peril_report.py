"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_peril_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability peril archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_liability_peril_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_peril_by_treaty_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_peril_by_contact_email(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_peril_by_contact_email_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_peril_by_contact_email_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_peril_by_contact_email_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_peril_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability peril re-rates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_liability_peril_by_contact_email_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_peril_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability peril re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_peril_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability peril recalculates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_liability_peril_by_treaty_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_peril_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_peril_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability peril reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_peril_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability peril screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



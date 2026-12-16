"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_hull_cancellation_by_contact_email(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_cancellation_by_contact_email_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_cancellation_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull cancellation posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_hull_cancellation_by_settlement_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_cancellation_by_contact_email_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



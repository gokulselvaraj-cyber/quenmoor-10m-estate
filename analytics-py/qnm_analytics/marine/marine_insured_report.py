"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_marine_insured_by_remarks(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_insured_by_contact_email(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_insured_by_contact_email_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_insured_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine insured posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_marine_insured_by_contact_email_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_insured_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine insured reports on once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_insured_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine insured flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_insured_by_contact_email_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_insured_by_remarks_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



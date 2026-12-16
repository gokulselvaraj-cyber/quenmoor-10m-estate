"""report.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_storage_journal_by_settlement_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_journal_by_storage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_journal_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage journal allocates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_storage_journal_by_approved_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_journal_by_storage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_journal_by_storage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



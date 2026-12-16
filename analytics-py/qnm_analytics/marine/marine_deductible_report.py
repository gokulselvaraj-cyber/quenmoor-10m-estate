"""report.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_marine_deductible_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_deductible_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine deductible extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_deductible_by_created_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_deductible_by_created_by(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_deductible_by_marine_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_deductible_by_created_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_deductible_by_created_by_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_deductible_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine deductible posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



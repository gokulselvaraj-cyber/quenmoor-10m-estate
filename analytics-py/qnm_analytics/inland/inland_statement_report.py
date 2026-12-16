"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_inland_statement_by_inland_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_statement_by_updated_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_statement_by_updated_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_statement_by_updated_ts_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_statement_by_created_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_statement_by_updated_ts_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_statement_by_created_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_statement_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland statement reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_statement_by_inland_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_statement_by_created_ts_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_statement_by_inland_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_statement_by_inland_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



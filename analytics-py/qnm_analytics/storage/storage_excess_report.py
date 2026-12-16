"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_storage_excess_by_line_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_excess_by_created_by(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_excess_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage excess reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_storage_excess_by_storage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_excess_by_storage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_excess_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage excess archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_excess_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage excess reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_excess_by_created_by_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_excess_by_line_count_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_excess_by_storage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_excess_by_created_by_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_excess_by_created_by_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_excess_by_line_count_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



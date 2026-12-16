"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_inspection_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit inspection reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_inspection_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit inspection validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_inspection_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_inspection_by_transit_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_inspection_by_created_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_inspection_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit inspection flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_inspection_by_created_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_inspection_by_created_ts_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_inspection_by_created_ts_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_inspection_by_created_ts_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_inspection_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit inspection validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



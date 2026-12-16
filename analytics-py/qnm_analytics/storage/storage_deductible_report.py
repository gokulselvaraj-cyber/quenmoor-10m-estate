"""report.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_deductible_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage deductible extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_deductible_by_cargo_class(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_deductible_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage deductible re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_deductible_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage deductible reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_deductible_by_updated_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_deductible_by_cargo_class_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_deductible_by_storage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_deductible_by_updated_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_deductible_by_cargo_class_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_deductible_by_cargo_class_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_deductible_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage deductible recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_deductible_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage deductible posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_deductible_by_updated_ts_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_deductible_by_cargo_class_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_deductible_by_storage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



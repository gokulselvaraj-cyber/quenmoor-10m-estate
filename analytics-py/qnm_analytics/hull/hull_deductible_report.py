"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_hull_deductible_by_hull_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_deductible_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull deductible allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_deductible_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull deductible recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_deductible_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull deductible flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_deductible_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull deductible posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_hull_deductible_by_peril_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_deductible_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull deductible extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_hull_deductible_by_peril_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_deductible_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull deductible archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_hull_deductible_by_hull_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_deductible_by_peril_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_deductible_by_insured_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_deductible_by_peril_code_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_deductible_by_insured_name_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_deductible_by_hull_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_deductible_by_insured_name_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



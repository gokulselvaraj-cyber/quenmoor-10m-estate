"""report.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_hull_slip_by_hull_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_slip_by_peril_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_slip_by_peril_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_slip_by_hull_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_slip_by_hull_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_slip_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull slip reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_hull_slip_by_peril_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_slip_by_line_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_slip_by_line_count_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_slip_by_peril_code_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_slip_by_line_count_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_slip_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull slip reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_slip_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull slip screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_hull_slip_by_hull_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_slip_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull slip loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_slip_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull slip reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_slip_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull slip archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_hull_slip_by_line_count_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



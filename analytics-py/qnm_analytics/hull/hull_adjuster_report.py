"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_hull_adjuster_by_hull_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_adjuster_by_treaty_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_adjuster_by_peril_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_adjuster_by_hull_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_adjuster_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull adjuster reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_hull_adjuster_by_treaty_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_adjuster_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull adjuster extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_adjuster_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull adjuster reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_adjuster_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull adjuster reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_hull_adjuster_by_treaty_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_adjuster_by_peril_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_adjuster_by_peril_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_adjuster_by_peril_code_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



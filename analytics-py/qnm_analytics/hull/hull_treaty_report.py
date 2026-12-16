"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_hull_treaty_by_hull_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_treaty_by_settlement_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_treaty_by_sum_insured(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_treaty_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull treaty flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_hull_treaty_by_hull_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_treaty_by_settlement_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_treaty_by_settlement_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_treaty_by_settlement_date_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_treaty_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull treaty validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_hull_treaty_by_sum_insured_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_treaty_by_sum_insured_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



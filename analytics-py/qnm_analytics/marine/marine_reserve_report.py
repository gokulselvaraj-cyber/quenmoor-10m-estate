"""report.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_marine_reserve_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_reserve_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine reserve loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_reserve_by_status_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_reserve_by_marine_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_reserve_by_marine_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_reserve_by_marine_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_reserve_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine reserve flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



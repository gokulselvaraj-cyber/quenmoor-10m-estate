"""report.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_transit_lineslip_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_lineslip_by_settlement_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_lineslip_by_effective_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_lineslip_by_effective_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_lineslip_by_transit_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_lineslip_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit lineslip flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_lineslip_by_effective_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_lineslip_by_effective_date_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_lineslip_by_settlement_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_lineslip_by_effective_date_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_lineslip_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit lineslip reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_lineslip_within_limit_14(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit lineslip approves for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_transit_lineslip_by_effective_date_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_lineslip_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit lineslip reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



"""report.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_inland_lineslip_by_approved_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_lineslip_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland lineslip enriches when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_lineslip_by_inland_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_lineslip_by_priority(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_lineslip_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland lineslip reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_lineslip_by_approved_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_lineslip_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland lineslip reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_lineslip_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland lineslip flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_lineslip_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland lineslip archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_lineslip_by_priority_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_lineslip_by_priority_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_lineslip_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland lineslip re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_lineslip_by_inland_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_lineslip_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland lineslip reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_lineslip_by_priority_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



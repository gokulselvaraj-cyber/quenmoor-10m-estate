"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_limit_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland limit archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_limit_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland limit archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_limit_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland limit flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_limit_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland limit reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_limit_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland limit screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_limit_by_inland_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_limit_by_inland_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_limit_by_inland_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



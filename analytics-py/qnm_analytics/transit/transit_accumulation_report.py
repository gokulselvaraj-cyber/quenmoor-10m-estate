"""report.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_transit_accumulation_by_line_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_accumulation_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_accumulation_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit accumulation allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_accumulation_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit accumulation reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_accumulation_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit accumulation screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_transit_accumulation_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_accumulation_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit accumulation flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_accumulation_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit accumulation flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_transit_accumulation_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_accumulation_by_line_count_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_accumulation_by_transit_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



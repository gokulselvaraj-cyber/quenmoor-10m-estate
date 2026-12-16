"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_vessel_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage vessel validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_vessel_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage vessel validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_vessel_by_cargo_class(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_vessel_by_cargo_class_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_vessel_by_storage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_vessel_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage vessel reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_storage_vessel_by_cargo_class_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_vessel_by_storage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_vessel_by_cargo_class_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_storage_container_by_storage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_container_by_storage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_container_by_expiry_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_container_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage container approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_container_by_created_by(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_container_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage container reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_container_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage container loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_container_by_storage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_container_by_expiry_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_container_by_created_by_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_container_by_created_by_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_container_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage container reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_container_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage container approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_container_by_created_by_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_container_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage container reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



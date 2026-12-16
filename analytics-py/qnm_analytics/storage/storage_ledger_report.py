"""report.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_storage_ledger_by_storage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_ledger_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage ledger flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_ledger_by_approved_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_ledger_by_approved_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_ledger_by_storage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_ledger_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage ledger re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_ledger_by_expiry_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_ledger_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage ledger screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_storage_ledger_by_storage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_ledger_by_storage_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_ledger_by_expiry_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_ledger_by_storage_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_ledger_by_storage_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



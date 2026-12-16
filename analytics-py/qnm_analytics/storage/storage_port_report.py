"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_storage_port_by_updated_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_port_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage port allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_storage_port_by_country_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_port_by_country_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_port_by_updated_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_port_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage port reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_port_by_storage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_port_by_storage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_port_by_storage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_port_by_updated_ts_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_port_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage port re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_port_by_updated_ts_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_port_by_updated_ts_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_port_by_updated_ts_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_port_by_country_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_port_by_updated_ts_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_port_by_storage_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_port_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage port enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



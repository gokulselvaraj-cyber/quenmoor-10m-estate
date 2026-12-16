"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_storage_retrocession_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_retrocession_by_storage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_retrocession_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage retrocession allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_retrocession_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_retrocession_by_storage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_retrocession_by_vessel_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_retrocession_by_storage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_retrocession_by_broker_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_retrocession_by_storage_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_retrocession_by_broker_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_retrocession_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage retrocession flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_retrocession_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage retrocession recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_retrocession_by_broker_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_retrocession_by_broker_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_retrocession_by_storage_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



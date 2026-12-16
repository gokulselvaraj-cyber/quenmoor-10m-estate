"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_storage_document_by_status_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_document_by_storage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_document_by_port_of_loading(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_document_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage document recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_document_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage document reports on once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_document_by_status_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_document_by_status_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_document_by_status_code_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_document_by_storage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_document_by_storage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_document_by_status_code_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_document_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage document loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_document_by_storage_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_document_by_storage_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



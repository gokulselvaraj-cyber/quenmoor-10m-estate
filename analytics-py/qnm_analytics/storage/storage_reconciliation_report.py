"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_storage_reconciliation_by_storage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_reconciliation_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage reconciliation extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_reconciliation_by_country_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_reconciliation_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage reconciliation validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_storage_reconciliation_by_quantity(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_reconciliation_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage reconciliation reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_reconciliation_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage reconciliation extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_storage_reconciliation_by_quantity_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_reconciliation_by_country_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_reconciliation_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage reconciliation archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_reconciliation_by_storage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



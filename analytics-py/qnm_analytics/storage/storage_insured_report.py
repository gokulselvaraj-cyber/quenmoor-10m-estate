"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_insured_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage insured flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_insured_by_remarks(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_insured_by_container_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_insured_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage insured validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_insured_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage insured extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_insured_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage insured extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_insured_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage insured enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_insured_within_limit_13(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage insured reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_storage_insured_by_remarks_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_insured_by_storage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



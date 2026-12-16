"""report.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_reinsurance_binder_by_gross_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_binder_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance binder reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_binder_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance binder posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_reinsurance_binder_by_gross_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_binder_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance binder re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_reinsurance_binder_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_binder_by_gross_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_binder_by_reinsurance_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_binder_by_reinsurance_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_binder_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_binder_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance binder recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_binder_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance binder validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



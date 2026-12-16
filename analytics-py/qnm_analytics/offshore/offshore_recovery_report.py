"""report.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_offshore_recovery_by_container_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_recovery_by_offshore_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_recovery_within_appetite_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore recovery loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_recovery_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore recovery reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_offshore_recovery_by_container_count_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_recovery_by_container_count_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_recovery_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore recovery recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_offshore_recovery_by_offshore_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_recovery_by_offshore_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_recovery_by_offshore_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_recovery_by_container_count_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_recovery_within_appetite_13(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore recovery allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_recovery_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore recovery extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_recovery_within_appetite_14(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore recovery validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_recovery_within_appetite_15(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore recovery validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_offshore_recovery_by_offshore_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_recovery_within_appetite_16(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore recovery flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_offshore_recovery_by_offshore_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



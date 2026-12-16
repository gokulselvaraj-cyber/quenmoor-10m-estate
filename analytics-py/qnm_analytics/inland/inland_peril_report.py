"""report.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_peril_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland peril archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_peril_by_inland_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_peril_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland peril reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_peril_by_inland_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_peril_by_inland_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_peril_by_expiry_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_peril_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland peril reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_inland_peril_by_inland_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_peril_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland peril allocates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_peril_by_expiry_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_peril_by_inland_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_peril_by_inland_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_peril_by_inland_ref_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_peril_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland peril validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_peril_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland peril reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_inland_peril_by_inland_ref_8(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_peril_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland peril flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_peril_by_container_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_peril_by_expiry_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



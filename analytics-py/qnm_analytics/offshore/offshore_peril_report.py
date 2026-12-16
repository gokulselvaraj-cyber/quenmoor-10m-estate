"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_offshore_peril_by_container_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_peril_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore peril allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_offshore_peril_by_container_count_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_peril_by_container_count_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_peril_by_surveyor_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_peril_by_surveyor_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_peril_by_surveyor_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_peril_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore peril recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_peril_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore peril extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_peril_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore peril allocates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



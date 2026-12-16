"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_transit_cancellation_by_reserve_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_cancellation_by_reserve_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_cancellation_by_reserve_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_cancellation_by_insured_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_cancellation_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit cancellation reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_cancellation_by_reserve_amount_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_cancellation_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit cancellation reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_cancellation_by_insured_name_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_cancellation_by_insured_name_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_cancellation_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



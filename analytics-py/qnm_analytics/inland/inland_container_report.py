"""report.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_inland_container_by_inland_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_container_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland container reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_container_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland container loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_container_by_voyage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_container_by_voyage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_container_by_inland_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_container_by_inland_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_container_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland container recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_container_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland container recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_container_by_voyage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_container_by_voyage_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_container_by_deductible_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_container_by_deductible_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_container_by_deductible_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_container_by_inland_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_container_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland container reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_container_by_voyage_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_container_by_inland_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_container_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland container archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_container_by_inland_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



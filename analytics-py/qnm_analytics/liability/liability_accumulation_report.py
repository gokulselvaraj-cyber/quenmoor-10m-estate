"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_accumulation_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability accumulation reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_accumulation_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability accumulation recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_liability_accumulation_by_approved_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_accumulation_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_accumulation_by_created_by(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_accumulation_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability accumulation reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_liability_accumulation_by_created_by_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_accumulation_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability accumulation recalculates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_liability_accumulation_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_accumulation_by_created_by_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_accumulation_by_liability_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_accumulation_by_created_by_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_accumulation_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability accumulation re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_liability_accumulation_by_created_by_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_accumulation_by_created_by_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_accumulation_by_liability_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_accumulation_by_created_by_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_accumulation_by_created_by_8(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_accumulation_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability accumulation flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



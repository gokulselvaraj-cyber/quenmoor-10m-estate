"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_surveyor_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit surveyor reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_surveyor_by_rate_pct(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_surveyor_by_rate_pct_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_surveyor_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_surveyor_by_transit_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_surveyor_by_rate_pct_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_surveyor_by_transit_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_surveyor_by_transit_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_surveyor_by_transit_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_surveyor_by_rate_pct_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_surveyor_by_deductible_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_surveyor_by_rate_pct_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_surveyor_by_deductible_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_surveyor_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit surveyor screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_surveyor_by_deductible_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_surveyor_by_deductible_amount_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_surveyor_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit surveyor recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_surveyor_by_deductible_amount_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



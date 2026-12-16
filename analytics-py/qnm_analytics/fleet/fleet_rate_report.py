"""report.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_fleet_rate_by_insured_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_rate_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_rate_by_insured_name_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_rate_by_insured_name_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_rate_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet rate extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_rate_by_insured_name_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_rate_by_updated_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_rate_by_updated_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_rate_by_insured_name_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_rate_by_insured_name_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_rate_by_insured_name_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_rate_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet rate enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_rate_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet rate reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_rate_by_updated_ts_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_rate_by_fleet_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_rate_by_updated_ts_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_rate_by_updated_ts_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_rate_by_updated_ts_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



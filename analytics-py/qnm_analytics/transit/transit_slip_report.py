"""report.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_transit_slip_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_slip_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit slip posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_slip_by_effective_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_slip_by_effective_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_slip_by_transit_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_slip_by_settlement_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_slip_by_effective_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_slip_by_transit_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_slip_by_effective_date_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_slip_by_transit_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_slip_by_transit_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_slip_by_effective_date_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_slip_by_settlement_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_slip_by_effective_date_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_slip_by_effective_date_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_slip_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit slip enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_slip_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit slip reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_slip_by_settlement_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



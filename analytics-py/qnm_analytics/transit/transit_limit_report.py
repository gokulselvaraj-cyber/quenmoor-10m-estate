"""report.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_transit_limit_by_sum_insured(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_limit_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit limit re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_limit_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit limit posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_limit_by_sum_insured_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_limit_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_limit_by_settlement_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_limit_by_settlement_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_limit_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit limit flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_transit_limit_by_transit_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_limit_by_settlement_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_limit_by_sum_insured_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_limit_by_transit_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_limit_by_sum_insured_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_limit_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit limit reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_limit_by_sum_insured_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



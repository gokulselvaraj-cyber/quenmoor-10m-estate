"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_quote_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit quote extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_quote_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit quote reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_transit_quote_by_created_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_quote_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit quote approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_quote_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_quote_by_created_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_quote_by_created_ts_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_quote_by_status_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_quote_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit quote allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_quote_by_transit_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_quote_by_created_ts_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_quote_by_created_ts_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_quote_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit quote loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_quote_by_transit_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



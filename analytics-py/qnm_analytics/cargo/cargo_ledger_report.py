"""report.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_cargo_ledger_by_remarks(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_ledger_by_cargo_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_ledger_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo ledger archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_cargo_ledger_by_cargo_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_ledger_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo ledger re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_ledger_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo ledger validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_ledger_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo ledger posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_cargo_ledger_by_cargo_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_ledger_by_created_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_ledger_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo ledger re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_ledger_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo ledger extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_cargo_ledger_by_remarks_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_ledger_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo ledger allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_cargo_ledger_by_created_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_ledger_by_remarks_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_ledger_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo ledger archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_cargo_ledger_by_created_ts_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_ledger_by_cargo_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_ledger_by_created_ts_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_ledger_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo ledger archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



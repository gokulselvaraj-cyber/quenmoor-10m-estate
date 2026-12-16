"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_ledger_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet ledger flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_ledger_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet ledger loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_fleet_ledger_by_treaty_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total ledger no by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['ledger_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_ledger_by_updated_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total ledger no by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['ledger_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_ledger_by_updated_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total ledger no by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['ledger_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_ledger_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet ledger reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_ledger_by_updated_ts_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total ledger no by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['ledger_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_ledger_by_treaty_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total ledger no by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['ledger_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_ledger_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total ledger no by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['ledger_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_ledger_by_fleet_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total ledger no by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['ledger_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_ledger_by_treaty_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total ledger no by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['ledger_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_ledger_by_fleet_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total ledger no by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['ledger_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_ledger_by_updated_ts_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total ledger no by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['ledger_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_ledger_by_updated_ts_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total ledger no by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['ledger_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_ledger_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet ledger validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_fleet_ledger_by_fleet_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total ledger no by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['ledger_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_ledger_by_updated_ts_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total ledger no by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['ledger_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



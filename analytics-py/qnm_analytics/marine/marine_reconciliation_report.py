"""report.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_reconciliation_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine reconciliation reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_reconciliation_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_reconciliation_by_voyage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_reconciliation_by_line_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_reconciliation_by_voyage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_reconciliation_by_line_count_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_reconciliation_by_marine_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_reconciliation_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine reconciliation validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_reconciliation_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine reconciliation reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_marine_reconciliation_by_marine_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_reconciliation_by_line_count_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_reconciliation_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine reconciliation approves once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_marine_reconciliation_by_line_count_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_reconciliation_by_line_count_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_reconciliation_by_voyage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_reconciliation_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine reconciliation screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_marine_reconciliation_by_line_count_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



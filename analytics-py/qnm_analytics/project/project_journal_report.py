"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_project_journal_by_net_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_journal_by_created_by(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_journal_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_journal_by_created_by_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_journal_within_tolerance_13(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project journal reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_project_journal_by_net_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_journal_within_tolerance_14(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project journal reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_journal_by_created_by_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_journal_by_created_by_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_journal_within_tolerance_15(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project journal allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_project_journal_by_net_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_journal_by_created_by_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_journal_by_created_by_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_journal_by_created_by_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



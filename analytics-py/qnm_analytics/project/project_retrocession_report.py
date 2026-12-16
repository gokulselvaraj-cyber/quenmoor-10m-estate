"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_retrocession_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project retrocession allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_retrocession_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_retrocession_by_peril_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_retrocession_by_rate_pct(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_retrocession_by_project_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_retrocession_by_project_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_retrocession_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project retrocession reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_retrocession_by_rate_pct_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_retrocession_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project retrocession flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_retrocession_by_rate_pct_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_retrocession_by_project_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_retrocession_by_peril_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_retrocession_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project retrocession screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_retrocession_by_rate_pct_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



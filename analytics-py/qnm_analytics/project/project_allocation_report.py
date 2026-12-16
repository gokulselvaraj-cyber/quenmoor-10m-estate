"""report.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_project_allocation_by_updated_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_allocation_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project allocation archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_allocation_by_lien_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_allocation_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_allocation_by_lien_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_allocation_by_lien_flag_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_allocation_by_updated_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_allocation_by_updated_ts_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_allocation_by_lien_flag_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_allocation_by_lien_flag_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_allocation_by_lien_flag_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_allocation_by_updated_ts_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



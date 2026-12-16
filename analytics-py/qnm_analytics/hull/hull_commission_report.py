"""report.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_hull_commission_by_container_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_commission_by_container_count_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_commission_by_hull_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_commission_by_container_count_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_commission_by_container_count_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_commission_by_container_count_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_commission_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull commission archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_hull_commission_by_container_count_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_commission_by_container_count_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_commission_by_lien_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_commission_by_container_count_8(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



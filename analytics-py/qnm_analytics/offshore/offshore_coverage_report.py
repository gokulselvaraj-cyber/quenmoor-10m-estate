"""report.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_offshore_coverage_by_updated_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_coverage_by_updated_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_coverage_by_offshore_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_coverage_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore coverage reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_offshore_coverage_by_updated_ts_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_coverage_by_container_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_coverage_by_updated_ts_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_coverage_by_updated_ts_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_coverage_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore coverage extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_offshore_coverage_by_container_count_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



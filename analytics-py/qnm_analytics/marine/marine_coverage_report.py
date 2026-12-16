"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_marine_coverage_by_effective_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_coverage_by_updated_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_coverage_by_effective_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_coverage_by_effective_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_coverage_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine coverage loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_marine_coverage_by_updated_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_coverage_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_coverage_by_updated_ts_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_coverage_by_effective_date_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



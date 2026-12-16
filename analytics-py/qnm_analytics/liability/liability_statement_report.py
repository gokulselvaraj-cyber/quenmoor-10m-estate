"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_liability_statement_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_statement_by_rate_pct(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_statement_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_statement_by_effective_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_statement_by_effective_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_statement_by_liability_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_statement_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability statement extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_liability_statement_by_liability_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_statement_by_rate_pct_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



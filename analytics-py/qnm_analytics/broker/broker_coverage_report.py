"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_broker_coverage_by_created_by(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_coverage_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker coverage reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_broker_coverage_by_rate_pct(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_coverage_by_rate_pct_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_coverage_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker coverage enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_coverage_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker coverage reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_broker_coverage_by_rate_pct_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_coverage_by_created_by_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_coverage_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_coverage_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_coverage_by_broker_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_coverage_by_broker_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_coverage_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker coverage loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_broker_coverage_by_created_by_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



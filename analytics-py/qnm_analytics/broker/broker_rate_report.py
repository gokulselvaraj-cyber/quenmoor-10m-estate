"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_broker_rate_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_rate_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker rate flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_rate_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker rate enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_broker_rate_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_rate_by_surveyor_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_rate_by_cancelled_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by cancelled flag with a share-of-total column."""
    grouped = frame.groupby('cancelled_flag', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_rate_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker rate loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_rate_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker rate loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_rate_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker rate flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_broker_rate_by_surveyor_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_rate_by_surveyor_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_rate_by_cancelled_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by cancelled flag with a share-of-total column."""
    grouped = frame.groupby('cancelled_flag', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_rate_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker rate approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_broker_rate_by_broker_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_rate_by_surveyor_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_rate_by_surveyor_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



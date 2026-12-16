"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_depot_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine depot enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_depot_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine depot screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_depot_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine depot loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_marine_depot_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_depot_by_created_by(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_depot_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_depot_by_marine_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_depot_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine depot reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_depot_by_marine_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_depot_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine depot loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_depot_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine depot validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_depot_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine depot reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_depot_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_depot_by_created_by_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



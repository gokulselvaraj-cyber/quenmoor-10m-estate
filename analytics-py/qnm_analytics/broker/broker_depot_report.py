"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_broker_depot_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_depot_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker depot archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_depot_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker depot recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_depot_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker depot re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_broker_depot_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_depot_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker depot posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_depot_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker depot extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_broker_depot_by_broker_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_depot_by_approved_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_depot_by_broker_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_depot_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker depot reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_depot_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker depot posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_depot_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker depot recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_broker_depot_by_broker_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_depot_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker depot approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



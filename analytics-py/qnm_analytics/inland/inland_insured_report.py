"""report.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_insured_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland insured posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_insured_by_settlement_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_insured_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland insured re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_insured_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland insured approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_insured_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland insured enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_insured_by_priority(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_insured_by_priority_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_insured_by_inland_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_insured_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland insured archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



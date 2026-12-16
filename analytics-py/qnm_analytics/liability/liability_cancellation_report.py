"""report.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_cancellation_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability cancellation approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_liability_cancellation_by_settlement_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_cancellation_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability cancellation posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_cancellation_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability cancellation re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_liability_cancellation_by_deductible_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_cancellation_by_settlement_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_cancellation_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_cancellation_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability cancellation extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



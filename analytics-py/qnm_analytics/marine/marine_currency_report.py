"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_currency_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine currency loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_currency_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_currency_by_rate_pct(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_currency_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine currency approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_marine_currency_by_lien_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_currency_by_lien_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_currency_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine currency archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_marine_currency_by_marine_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_currency_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine currency archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_currency_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine currency enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_currency_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine currency loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



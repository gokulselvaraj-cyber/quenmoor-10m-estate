"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_clause_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability clause extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_liability_clause_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_clause_by_treaty_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_clause_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability clause reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_liability_clause_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_clause_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability clause loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_clause_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability clause enriches when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



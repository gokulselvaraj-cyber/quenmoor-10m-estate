"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_liability_claim_by_created_by(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_claim_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability claim reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_liability_claim_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_claim_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_claim_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability claim screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_claim_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability claim recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



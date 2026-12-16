"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_ledger_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability ledger enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_liability_ledger_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_ledger_by_remarks(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_ledger_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_ledger_by_remarks_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_ledger_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability ledger posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_ledger_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability ledger reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



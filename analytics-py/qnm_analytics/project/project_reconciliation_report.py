"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_reconciliation_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project reconciliation extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_reconciliation_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project reconciliation reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_reconciliation_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project reconciliation flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_reconciliation_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project reconciliation posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_reconciliation_by_status_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_reconciliation_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_reconciliation_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project reconciliation loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_project_policy_by_insured_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_policy_by_effective_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_policy_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project policy flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_policy_by_effective_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_policy_by_effective_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_policy_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project policy posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



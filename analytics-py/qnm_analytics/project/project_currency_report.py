"""report.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_currency_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project currency archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_currency_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project currency screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_currency_by_cargo_class(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_currency_by_cargo_class_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_currency_by_cargo_class_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



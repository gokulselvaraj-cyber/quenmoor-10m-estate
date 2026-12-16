"""report.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_payment_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project payment re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_payment_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project payment allocates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_payment_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_payment_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project payment reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_payment_by_tax_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_payment_by_tax_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_payment_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project payment re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_payment_by_tax_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_payment_by_project_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



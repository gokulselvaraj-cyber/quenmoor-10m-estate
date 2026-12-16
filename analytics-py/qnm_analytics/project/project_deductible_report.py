"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_project_deductible_by_gross_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_deductible_by_gross_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_deductible_by_gross_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_deductible_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project deductible reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_deductible_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_deductible_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project deductible validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_deductible_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project deductible approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_deductible_by_project_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_deductible_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project deductible archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_deductible_by_gross_amount_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_deductible_by_project_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_deductible_by_gross_amount_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_deductible_by_gross_amount_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_deductible_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_deductible_by_gross_amount_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_deductible_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project deductible allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_deductible_by_gross_amount_8(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



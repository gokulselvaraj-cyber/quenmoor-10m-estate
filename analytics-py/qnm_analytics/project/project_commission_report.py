"""report.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_project_commission_by_net_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_commission_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_commission_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project commission posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_commission_by_project_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_commission_by_project_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_commission_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project commission enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_commission_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project commission recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_commission_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project commission reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_commission_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project commission loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_commission_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project commission posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_commission_by_sum_insured(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_commission_by_project_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_commission_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project commission validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_commission_by_net_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_commission_by_net_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_commission_by_sum_insured_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_commission_by_project_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_commission_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project commission approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_commission_by_net_amount_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



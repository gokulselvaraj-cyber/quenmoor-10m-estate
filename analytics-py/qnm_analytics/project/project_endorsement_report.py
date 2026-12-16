"""report.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_endorsement_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project endorsement extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_project_endorsement_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_endorsement_by_updated_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_endorsement_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project endorsement extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_endorsement_by_status_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_endorsement_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project endorsement reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_project_endorsement_by_project_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_endorsement_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project endorsement extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_endorsement_by_project_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_endorsement_by_updated_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_endorsement_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project endorsement re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_endorsement_by_status_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_endorsement_by_updated_ts_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_endorsement_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project endorsement allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_endorsement_by_status_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_endorsement_by_status_code_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_endorsement_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project endorsement flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_endorsement_by_project_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



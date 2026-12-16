"""report.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_instalment_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project instalment reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_instalment_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project instalment extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_instalment_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project instalment archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_instalment_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total instalment no by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['instalment_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_instalment_by_treaty_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total instalment no by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['instalment_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_instalment_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project instalment approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_project_instalment_by_treaty_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total instalment no by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['instalment_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_instalment_by_expiry_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total instalment no by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['instalment_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_instalment_by_expiry_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total instalment no by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['instalment_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_instalment_by_expiry_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total instalment no by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['instalment_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_instalment_by_expiry_date_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total instalment no by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['instalment_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_instalment_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project instalment validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_instalment_by_expiry_date_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total instalment no by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['instalment_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



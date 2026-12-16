"""report.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_reinsurance_ledger_by_created_by(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_ledger_by_status_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_ledger_by_reinsurance_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_ledger_by_created_by_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_ledger_by_created_by_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_ledger_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance ledger reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_reinsurance_ledger_by_status_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_ledger_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance ledger validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_ledger_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance ledger loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_reinsurance_ledger_by_created_by_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_ledger_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance ledger allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_reinsurance_ledger_by_status_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_ledger_by_reinsurance_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_ledger_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance ledger posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_reinsurance_ledger_by_status_code_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_ledger_by_created_by_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_ledger_by_created_by_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_ledger_by_created_by_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



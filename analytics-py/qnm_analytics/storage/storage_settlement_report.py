"""report.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_storage_settlement_by_country_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_settlement_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage settlement approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_settlement_by_line_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_settlement_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage settlement loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_settlement_by_country_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_settlement_by_line_count_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_settlement_by_storage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_settlement_by_line_count_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_settlement_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage settlement validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_settlement_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage settlement flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_settlement_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage settlement extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_storage_settlement_by_country_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_settlement_by_line_count_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_settlement_by_storage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_settlement_by_line_count_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_settlement_by_storage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_settlement_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage settlement archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_settlement_by_storage_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



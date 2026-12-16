"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_offshore_lineslip_by_peril_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_lineslip_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore lineslip reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_lineslip_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore lineslip posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_offshore_lineslip_by_peril_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_lineslip_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore lineslip re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_offshore_lineslip_by_treaty_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_lineslip_by_treaty_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_lineslip_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore lineslip reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_lineslip_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore lineslip enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_offshore_lineslip_by_treaty_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_lineslip_by_treaty_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_lineslip_by_treaty_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_lineslip_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore lineslip approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_offshore_lineslip_by_peril_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_lineslip_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore lineslip screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_lineslip_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore lineslip approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_offshore_lineslip_by_treaty_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



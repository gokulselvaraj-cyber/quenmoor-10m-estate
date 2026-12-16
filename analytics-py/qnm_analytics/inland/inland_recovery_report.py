"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_recovery_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland recovery archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_recovery_by_currency_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by currency code with a share-of-total column."""
    grouped = frame.groupby('currency_code', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_recovery_by_country_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_recovery_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland recovery loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_recovery_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland recovery validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_recovery_by_country_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_recovery_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland recovery recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_recovery_by_country_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_recovery_by_inland_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_recovery_by_inland_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_recovery_by_currency_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by currency code with a share-of-total column."""
    grouped = frame.groupby('currency_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_recovery_by_currency_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by currency code with a share-of-total column."""
    grouped = frame.groupby('currency_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_recovery_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland recovery posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_recovery_by_currency_code_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by currency code with a share-of-total column."""
    grouped = frame.groupby('currency_code', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_recovery_by_country_code_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_recovery_by_country_code_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



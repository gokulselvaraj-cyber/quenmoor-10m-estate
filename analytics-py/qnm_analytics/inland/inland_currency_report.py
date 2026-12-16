"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_currency_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland currency validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_currency_by_currency_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by currency code with a share-of-total column."""
    grouped = frame.groupby('currency_code', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_currency_by_inland_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_currency_by_effective_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_currency_by_effective_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_currency_by_inland_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_currency_by_currency_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by currency code with a share-of-total column."""
    grouped = frame.groupby('currency_code', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_currency_by_effective_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_currency_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland currency enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_currency_by_effective_date_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



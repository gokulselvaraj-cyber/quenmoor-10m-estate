"""report.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_offshore_voyage_by_country_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_voyage_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore voyage reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_offshore_voyage_by_offshore_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_voyage_by_gross_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_voyage_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore voyage screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_voyage_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore voyage screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_voyage_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore voyage re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



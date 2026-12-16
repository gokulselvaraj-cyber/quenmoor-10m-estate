"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_offshore_hold_by_gross_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_hold_by_gross_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_hold_by_offshore_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_hold_by_offshore_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_hold_by_offshore_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_hold_by_gross_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_hold_by_country_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_hold_by_offshore_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_hold_by_gross_amount_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_hold_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore hold reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



"""report.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_transit_rate_by_tax_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_rate_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit rate archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_rate_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit rate posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_rate_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_rate_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit rate reverses for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_rate_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit rate posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_transit_rate_by_tax_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_rate_by_reserve_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_rate_by_transit_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_rate_by_transit_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_rate_by_tax_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



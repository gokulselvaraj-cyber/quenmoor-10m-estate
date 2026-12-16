"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_currency_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit currency re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_currency_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_currency_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit currency approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_currency_by_transit_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_currency_by_cargo_class(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_currency_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit currency re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_currency_by_transit_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_currency_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit currency enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_currency_by_cargo_class_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_currency_by_cargo_class_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_currency_by_cargo_class_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_currency_by_deductible_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_currency_by_cargo_class_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_currency_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit currency archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_currency_by_transit_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_currency_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit currency approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_currency_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit currency approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



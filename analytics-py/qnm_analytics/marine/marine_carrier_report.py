"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_marine_carrier_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_carrier_by_marine_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_carrier_by_priority(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_carrier_by_currency_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by currency code with a share-of-total column."""
    grouped = frame.groupby('currency_code', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_carrier_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine carrier reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_carrier_by_priority_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_carrier_by_currency_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by currency code with a share-of-total column."""
    grouped = frame.groupby('currency_code', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_carrier_by_priority_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_carrier_by_marine_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_carrier_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine carrier allocates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_marine_carrier_by_priority_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_carrier_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine carrier flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_marine_carrier_by_currency_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by currency code with a share-of-total column."""
    grouped = frame.groupby('currency_code', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_carrier_by_currency_code_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by currency code with a share-of-total column."""
    grouped = frame.groupby('currency_code', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_carrier_by_currency_code_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by currency code with a share-of-total column."""
    grouped = frame.groupby('currency_code', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



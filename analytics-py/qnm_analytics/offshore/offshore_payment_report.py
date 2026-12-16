"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_payment_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore payment reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_offshore_payment_by_line_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_payment_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore payment recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_offshore_payment_by_offshore_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_payment_by_sum_insured(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_payment_by_sum_insured_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_payment_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore payment allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_offshore_payment_by_line_count_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_payment_by_line_count_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_payment_by_offshore_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_payment_by_sum_insured_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



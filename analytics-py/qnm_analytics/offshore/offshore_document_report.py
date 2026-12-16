"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_document_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore document re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_document_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore document recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_document_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore document flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_offshore_document_by_offshore_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_document_by_offshore_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_document_by_line_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_document_by_offshore_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_document_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore document re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_offshore_document_by_line_count_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_document_by_reserve_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_document_by_offshore_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_document_by_line_count_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_document_by_reserve_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_document_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore document loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_document_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore document enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_offshore_document_by_reserve_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



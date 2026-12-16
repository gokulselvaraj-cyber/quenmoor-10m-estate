"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_liability_currency_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_currency_by_gross_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_currency_by_created_by(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_currency_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability currency reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_currency_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability currency allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_liability_currency_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_currency_by_liability_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_currency_by_created_by_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_currency_by_liability_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_currency_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability currency allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_liability_currency_by_liability_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_currency_by_gross_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_currency_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability currency approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_liability_currency_by_gross_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_currency_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability currency recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_liability_currency_by_gross_amount_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_currency_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability currency flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_liability_currency_by_gross_amount_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_currency_by_gross_amount_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_marine_renewal_by_created_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_renewal_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine renewal approves for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_marine_renewal_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_renewal_by_created_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_renewal_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine renewal screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_marine_renewal_by_created_ts_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_renewal_by_marine_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_renewal_by_gross_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_renewal_by_created_ts_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_renewal_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine renewal posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_renewal_within_tolerance_13(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine renewal extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_renewal_by_created_ts_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_renewal_by_marine_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_renewal_by_gross_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_renewal_by_gross_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



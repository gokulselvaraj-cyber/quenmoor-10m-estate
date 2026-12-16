"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_storage_certificate_by_sum_insured(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_certificate_by_storage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_certificate_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage certificate allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_certificate_by_sum_insured_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_certificate_by_sum_insured_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_certificate_by_storage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_certificate_by_sum_insured_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_certificate_by_contact_email(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_certificate_by_contact_email_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_certificate_by_sum_insured_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_certificate_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage certificate extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_certificate_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage certificate posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_certificate_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage certificate loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_certificate_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage certificate enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_storage_certificate_by_storage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



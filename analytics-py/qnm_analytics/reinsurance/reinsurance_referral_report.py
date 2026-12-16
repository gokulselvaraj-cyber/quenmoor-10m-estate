"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_reinsurance_referral_by_reinsurance_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_referral_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance referral screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_referral_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance referral re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_referral_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance referral validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_referral_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance referral posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_reinsurance_referral_by_reinsurance_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_referral_by_status_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_referral_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance referral archives for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_referral_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance referral enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_referral_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance referral allocates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_reinsurance_referral_by_status_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_referral_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance referral allocates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_referral_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance referral reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_reinsurance_referral_by_status_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_referral_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance referral enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_reinsurance_referral_by_status_code_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



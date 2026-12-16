"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_retrocession_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine retrocession reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_marine_retrocession_by_insured_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_retrocession_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine retrocession reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_retrocession_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine retrocession archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_retrocession_within_limit_13(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine retrocession loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_marine_retrocession_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_retrocession_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine retrocession re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_retrocession_within_limit_14(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine retrocession posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_retrocession_by_insured_name_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_retrocession_by_insured_name_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_retrocession_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine retrocession validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_marine_retrocession_by_marine_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_retrocession_by_treaty_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_retrocession_by_marine_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_retrocession_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine retrocession validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_retrocession_by_marine_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_retrocession_by_insured_name_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_retrocession_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine retrocession flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_marine_retrocession_by_insured_name_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



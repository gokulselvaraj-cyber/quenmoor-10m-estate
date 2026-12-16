"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_liability_cession_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_cession_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_cession_by_liability_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_cession_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_cession_by_liability_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_cession_by_liability_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_cession_by_liability_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_cession_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability cession extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_cession_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability cession extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_cession_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability cession loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_cession_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability cession reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_liability_cession_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_cession_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability cession extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_liability_cession_by_liability_ref_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_cession_by_liability_ref_8(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_cession_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability cession archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_liability_cession_by_liability_ref_9(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



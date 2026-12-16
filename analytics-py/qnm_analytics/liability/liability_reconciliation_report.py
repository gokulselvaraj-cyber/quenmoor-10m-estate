"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_reconciliation_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability reconciliation posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_liability_reconciliation_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_reconciliation_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability reconciliation reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_liability_reconciliation_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_reconciliation_by_liability_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_reconciliation_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability reconciliation posts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_reconciliation_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability reconciliation allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_liability_reconciliation_by_voyage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_reconciliation_by_liability_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_reconciliation_by_liability_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_reconciliation_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability reconciliation reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_liability_reconciliation_by_voyage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_reconciliation_by_voyage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_reconciliation_by_liability_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_reconciliation_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability reconciliation posts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_reconciliation_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability reconciliation extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_liability_reconciliation_by_deductible_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_reconciliation_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability reconciliation reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_reconciliation_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability reconciliation re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_liability_reconciliation_by_voyage_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



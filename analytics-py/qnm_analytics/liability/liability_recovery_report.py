"""report.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_liability_recovery_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_recovery_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability recovery posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_liability_recovery_by_port_of_loading(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_recovery_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability recovery reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_liability_recovery_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_recovery_by_effective_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_recovery_by_port_of_loading_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_recovery_by_effective_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_recovery_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability recovery loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_recovery_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability recovery extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_liability_recovery_by_effective_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_recovery_by_port_of_loading_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_recovery_by_effective_date_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_recovery_by_liability_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_recovery_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability recovery enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



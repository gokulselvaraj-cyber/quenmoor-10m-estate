"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_coverage_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability coverage allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_liability_coverage_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_coverage_by_effective_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_coverage_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_coverage_by_remarks(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_coverage_by_effective_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_coverage_by_remarks_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_coverage_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability coverage loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_coverage_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability coverage reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_liability_coverage_by_liability_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_coverage_by_liability_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_coverage_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability coverage reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_liability_coverage_by_liability_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_coverage_by_effective_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_coverage_by_remarks_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_coverage_by_liability_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_coverage_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability coverage posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_liability_coverage_by_effective_date_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_coverage_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability coverage allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_liability_coverage_by_liability_ref_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



"""report.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_cargo_journal_by_cargo_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_journal_by_treaty_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_journal_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo journal screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_cargo_journal_by_treaty_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_journal_by_cargo_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_journal_by_treaty_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_journal_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo journal archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_cargo_journal_by_vessel_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_journal_by_vessel_name_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_journal_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo journal screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_cargo_journal_by_treaty_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_journal_by_vessel_name_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_journal_by_cargo_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_journal_by_treaty_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_journal_by_cargo_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



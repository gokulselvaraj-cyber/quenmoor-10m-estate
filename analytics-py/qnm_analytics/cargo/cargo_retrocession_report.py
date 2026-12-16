"""report.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_cargo_retrocession_by_country_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total retrocession no by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['retrocession_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_retrocession_by_country_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total retrocession no by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['retrocession_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_retrocession_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo retrocession validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_retrocession_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo retrocession enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_cargo_retrocession_by_cargo_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total retrocession no by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['retrocession_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_retrocession_by_cargo_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total retrocession no by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['retrocession_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_retrocession_by_cargo_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total retrocession no by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['retrocession_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



"""report.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_container_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability container reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_liability_container_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container no by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['container_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_container_by_insured_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container no by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['container_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_container_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability container screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_liability_container_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container no by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['container_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_container_by_lien_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container no by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['container_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_container_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability container recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_liability_container_by_liability_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container no by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['container_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_container_by_liability_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container no by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['container_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



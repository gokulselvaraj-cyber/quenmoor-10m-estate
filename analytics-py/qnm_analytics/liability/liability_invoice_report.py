"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_invoice_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability invoice flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_invoice_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability invoice recalculates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_liability_invoice_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_invoice_by_sum_insured(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_invoice_by_sum_insured_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_invoice_by_sum_insured_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_invoice_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



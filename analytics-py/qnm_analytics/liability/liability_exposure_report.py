"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_liability_exposure_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_exposure_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_exposure_by_liability_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_exposure_by_quantity(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_exposure_by_sum_insured(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_exposure_by_liability_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_exposure_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability exposure re-rates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_exposure_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability exposure flags ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_liability_exposure_by_liability_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_exposure_by_sum_insured_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_exposure_by_sum_insured_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_exposure_by_sum_insured_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_exposure_by_quantity_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_exposure_by_liability_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



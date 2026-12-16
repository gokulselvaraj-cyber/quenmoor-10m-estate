"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_offshore_exposure_by_peril_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_exposure_by_peril_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_exposure_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore exposure flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_offshore_exposure_by_offshore_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_exposure_by_sum_insured(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_exposure_by_peril_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_exposure_by_offshore_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



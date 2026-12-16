"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_transit_insured_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total insured no by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['insured_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_insured_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit insured validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_insured_by_remarks(frame: pd.DataFrame) -> pd.DataFrame:
    """Total insured no by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['insured_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_insured_by_transit_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total insured no by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['insured_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_insured_by_effective_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total insured no by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['insured_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_insured_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit insured recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_insured_by_effective_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total insured no by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['insured_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_insured_by_effective_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total insured no by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['insured_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



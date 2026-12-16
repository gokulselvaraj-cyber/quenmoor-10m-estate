"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_transit_salvage_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_salvage_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit salvage screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_salvage_by_transit_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_salvage_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit salvage validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_salvage_by_transit_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_salvage_by_created_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_salvage_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit salvage reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



"""report.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_reserve_within_tolerance_13(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit reserve posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_reserve_by_voyage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_reserve_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_reserve_by_voyage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_reserve_by_voyage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_reserve_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit reserve allocates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_reserve_by_transit_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_reserve_by_voyage_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_reserve_by_transit_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_reserve_by_voyage_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_reserve_by_country_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



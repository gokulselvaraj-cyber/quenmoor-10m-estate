"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_hull_vessel_by_hull_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_vessel_by_hull_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_vessel_by_hull_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_vessel_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull vessel flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_hull_vessel_by_rate_pct(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_vessel_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull vessel loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_vessel_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull vessel approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_hull_vessel_by_gross_weight_kg(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_vessel_by_hull_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_vessel_by_gross_weight_kg_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_vessel_by_rate_pct_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_vessel_by_hull_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_vessel_by_gross_weight_kg_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_vessel_by_rate_pct_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_vessel_by_hull_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_vessel_by_rate_pct_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_vessel_by_hull_ref_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



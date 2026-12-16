"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_inspection_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet inspection reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_inspection_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_inspection_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet inspection reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_fleet_inspection_by_rate_pct(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_inspection_by_rate_pct_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_inspection_by_fleet_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_inspection_by_rate_pct_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_inspection_by_rate_pct_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_inspection_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet inspection extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_inspection_by_fleet_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_inspection_by_container_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_inspection_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet inspection approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_inspection_by_rate_pct_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_inspection_by_rate_pct_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_inspection_by_fleet_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



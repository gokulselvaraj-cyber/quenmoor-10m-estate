"""report.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_fleet_claim_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_claim_by_line_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_claim_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet claim re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_claim_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet claim archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_fleet_claim_by_fleet_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_claim_by_fleet_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_claim_by_line_count_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_claim_by_line_count_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_claim_by_fleet_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_claim_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet claim flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



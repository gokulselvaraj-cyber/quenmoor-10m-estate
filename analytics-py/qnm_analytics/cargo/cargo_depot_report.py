"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_depot_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo depot recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_cargo_depot_by_cargo_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_depot_by_port_of_loading(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_depot_by_port_of_loading_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_depot_by_port_of_loading_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_depot_by_cargo_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_depot_by_reserve_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



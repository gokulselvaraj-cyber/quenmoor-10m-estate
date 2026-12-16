"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_route_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage route screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_route_by_port_of_discharge(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_route_by_storage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_route_by_gross_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_route_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage route enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_route_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage route screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_route_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage route recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_route_by_port_of_discharge_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_route_by_storage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_route_by_storage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_route_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage route extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_route_by_port_of_discharge_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_fleet_reserve_by_created_by(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_reserve_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet reserve flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_reserve_by_cancelled_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by cancelled flag with a share-of-total column."""
    grouped = frame.groupby('cancelled_flag', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_reserve_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet reserve re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_reserve_by_created_by_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_reserve_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_reserve_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet reserve allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_reserve_by_fleet_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_reserve_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet reserve flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_reserve_by_fleet_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_reserve_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet reserve enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_reserve_by_fleet_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_reserve_by_fleet_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_reserve_by_cancelled_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by cancelled flag with a share-of-total column."""
    grouped = frame.groupby('cancelled_flag', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_reserve_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet reserve reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_reserve_by_fleet_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_reserve_by_cancelled_flag_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by cancelled flag with a share-of-total column."""
    grouped = frame.groupby('cancelled_flag', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_reserve_by_cancelled_flag_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by cancelled flag with a share-of-total column."""
    grouped = frame.groupby('cancelled_flag', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_reserve_by_cancelled_flag_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by cancelled flag with a share-of-total column."""
    grouped = frame.groupby('cancelled_flag', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



"""report.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_manifest_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet manifest validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_manifest_by_remarks(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_manifest_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_manifest_by_remarks_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_manifest_by_remarks_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_manifest_by_settlement_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_manifest_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet manifest screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_fleet_manifest_by_settlement_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_manifest_by_settlement_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_manifest_by_fleet_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_manifest_by_fleet_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_manifest_by_fleet_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_manifest_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet manifest archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_manifest_by_remarks_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_manifest_by_settlement_date_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_manifest_by_settlement_date_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_manifest_by_fleet_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_manifest_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet manifest posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_manifest_by_remarks_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



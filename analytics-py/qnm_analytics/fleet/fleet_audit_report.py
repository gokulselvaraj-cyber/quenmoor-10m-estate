"""report.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_fleet_audit_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_audit_by_expiry_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_audit_by_approved_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_audit_by_expiry_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_audit_by_approved_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_audit_by_approved_flag_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_audit_by_expiry_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_audit_by_expiry_date_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_audit_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet audit reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_audit_by_expiry_date_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_audit_by_expiry_date_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_audit_by_fleet_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_audit_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet audit allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_audit_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet audit approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_audit_by_fleet_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_audit_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet audit posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_audit_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet audit reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



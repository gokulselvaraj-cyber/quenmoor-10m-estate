"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_fleet_port_by_contact_email(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_port_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet port validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_fleet_port_by_contact_email_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_port_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_port_by_fleet_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_port_by_contact_email_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_port_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet port flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_port_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet port reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_fleet_port_by_expiry_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_port_by_fleet_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_port_by_expiry_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_port_by_expiry_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_port_by_contact_email_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_port_by_fleet_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_port_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet port reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_port_by_fleet_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_port_by_expiry_date_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_port_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet port reverses once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_port_by_expiry_date_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_port_by_contact_email_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



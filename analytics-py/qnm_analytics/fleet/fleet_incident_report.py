"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_incident_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet incident reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_incident_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet incident flags ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_incident_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet incident enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_incident_by_created_by(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_incident_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet incident approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_incident_by_insured_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_incident_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet incident reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_incident_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_incident_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet incident flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_incident_by_created_by_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_incident_by_created_by_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_incident_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet incident screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



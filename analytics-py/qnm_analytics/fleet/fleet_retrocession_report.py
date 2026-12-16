"""report.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_fleet_retrocession_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_retrocession_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet retrocession approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_retrocession_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet retrocession archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_fleet_retrocession_by_fleet_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_retrocession_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet retrocession extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_fleet_retrocession_by_fleet_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



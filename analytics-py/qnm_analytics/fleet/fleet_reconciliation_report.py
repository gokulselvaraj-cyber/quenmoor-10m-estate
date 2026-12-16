"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_fleet_reconciliation_by_insured_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reconciliation no by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['reconciliation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_reconciliation_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reconciliation no by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['reconciliation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_reconciliation_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet reconciliation allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_reconciliation_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet reconciliation enriches when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_fleet_reconciliation_by_insured_name_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reconciliation no by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['reconciliation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_reconciliation_by_effective_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reconciliation no by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['reconciliation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



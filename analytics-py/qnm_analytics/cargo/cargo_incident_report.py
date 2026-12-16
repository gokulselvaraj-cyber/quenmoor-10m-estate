"""report.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_cargo_incident_by_voyage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total incident no by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['incident_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_incident_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo incident validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_cargo_incident_by_approved_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total incident no by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['incident_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_incident_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo incident posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_cargo_incident_by_approved_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total incident no by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['incident_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_incident_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo incident screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_cargo_incident_by_approved_flag_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total incident no by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['incident_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_incident_by_voyage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total incident no by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['incident_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_incident_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo incident reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_cargo_incident_by_approved_flag_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total incident no by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['incident_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



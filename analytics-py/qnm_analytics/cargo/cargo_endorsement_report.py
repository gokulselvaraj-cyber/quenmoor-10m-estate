"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_cargo_endorsement_by_net_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_endorsement_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo endorsement reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_cargo_endorsement_by_insured_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_endorsement_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo endorsement enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_endorsement_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo endorsement recalculates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_cargo_endorsement_by_net_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_endorsement_by_insured_name_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_endorsement_by_net_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_endorsement_by_cargo_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_endorsement_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo endorsement reports on once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_cargo_endorsement_by_insured_name_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_endorsement_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo endorsement re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_endorsement_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo endorsement reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_endorsement_within_tolerance_13(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo endorsement re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_cargo_endorsement_by_insured_name_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



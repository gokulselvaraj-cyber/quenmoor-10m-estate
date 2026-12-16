"""report.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_cargo_manifest_by_container_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_manifest_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo manifest flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_cargo_manifest_by_country_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_manifest_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo manifest reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_manifest_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo manifest re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_manifest_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo manifest screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_manifest_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo manifest enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_cargo_manifest_by_country_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_manifest_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo manifest loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_cargo_manifest_by_cargo_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



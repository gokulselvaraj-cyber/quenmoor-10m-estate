"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_fleet_endorsement_by_cargo_class(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_endorsement_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet endorsement screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_endorsement_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet endorsement re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_endorsement_by_cargo_class_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_endorsement_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet endorsement extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_endorsement_by_surveyor_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_endorsement_by_cargo_class_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_endorsement_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet endorsement validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_endorsement_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_endorsement_by_surveyor_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



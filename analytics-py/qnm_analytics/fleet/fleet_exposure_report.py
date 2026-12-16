"""report.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_exposure_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet exposure loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_exposure_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_exposure_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet exposure reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_fleet_exposure_by_fleet_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_exposure_within_appetite_12(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet exposure allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_exposure_within_appetite_13(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet exposure screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_exposure_by_fleet_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



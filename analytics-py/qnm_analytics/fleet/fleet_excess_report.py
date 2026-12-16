"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_excess_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet excess approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_excess_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_excess_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet excess recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_excess_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet excess validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_excess_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet excess archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_excess_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_excess_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



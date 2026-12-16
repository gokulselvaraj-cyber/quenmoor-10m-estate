"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_fleet_coverage_by_lien_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_coverage_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet coverage posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_coverage_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet coverage allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_coverage_by_settlement_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_coverage_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet coverage allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_coverage_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet coverage screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_coverage_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_hull_hold_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull hold loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_hull_hold_by_hull_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_hold_by_settlement_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_hold_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull hold reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_hull_hold_by_hull_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



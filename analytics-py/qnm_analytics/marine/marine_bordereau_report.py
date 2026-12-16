"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_bordereau_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine bordereau allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_bordereau_by_port_of_discharge(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_bordereau_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_bordereau_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine bordereau approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_bordereau_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine bordereau recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_bordereau_by_port_of_discharge_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_bordereau_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine bordereau flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_marine_bordereau_by_marine_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



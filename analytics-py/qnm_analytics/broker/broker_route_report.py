"""report.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_broker_route_by_line_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_route_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker route loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_broker_route_by_cargo_class(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_route_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker route reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_broker_route_by_cargo_class_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_route_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_route_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker route posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_broker_route_by_cargo_class_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_route_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



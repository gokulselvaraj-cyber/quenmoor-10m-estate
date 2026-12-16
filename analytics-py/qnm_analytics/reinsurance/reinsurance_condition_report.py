"""report.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_reinsurance_condition_by_reinsurance_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_condition_within_appetite_12(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance condition enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_reinsurance_condition_by_port_of_loading(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_condition_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance condition reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_condition_within_appetite_13(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance condition re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_reinsurance_condition_by_port_of_loading_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_condition_by_created_by(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_condition_by_created_by_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_condition_by_created_by_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



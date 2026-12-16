"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_reinsurance_voyage_by_created_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_voyage_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance voyage flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_voyage_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance voyage approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_reinsurance_voyage_by_reinsurance_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_voyage_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance voyage loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_reinsurance_voyage_by_port_of_loading(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_voyage_by_reinsurance_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



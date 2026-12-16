"""report.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_broker_ledger_by_net_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_ledger_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker ledger validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_broker_ledger_by_net_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_ledger_by_net_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_ledger_by_net_amount_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_ledger_by_quantity(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_ledger_by_net_amount_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_ledger_by_quantity_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_ledger_by_net_amount_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_ledger_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker ledger allocates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_ledger_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker ledger approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



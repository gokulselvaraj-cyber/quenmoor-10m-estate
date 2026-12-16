"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_broker_payment_by_quantity(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_payment_by_quantity_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_payment_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker payment loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_broker_payment_by_quantity_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_payment_by_quantity_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_payment_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker payment validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_payment_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker payment reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_broker_payment_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_payment_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_payment_by_port_of_loading(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_payment_by_broker_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_payment_by_quantity_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_payment_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker payment validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



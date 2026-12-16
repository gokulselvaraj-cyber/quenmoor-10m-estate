"""report.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_broker_port_by_lien_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_port_by_cargo_class(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_port_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_port_by_lien_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_port_by_lien_flag_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_port_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker port approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_broker_port_by_cargo_class_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_port_by_cargo_class_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_port_by_cargo_class_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_port_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_port_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker port enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_port_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker port enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



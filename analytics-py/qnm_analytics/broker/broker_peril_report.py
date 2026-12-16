"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_broker_peril_by_port_of_discharge(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_peril_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker peril reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_broker_peril_by_port_of_discharge_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_peril_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker peril reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_broker_peril_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_peril_by_expiry_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_peril_by_port_of_discharge_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_peril_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_peril_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker peril reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_peril_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker peril reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_peril_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker peril re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_broker_peril_by_broker_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



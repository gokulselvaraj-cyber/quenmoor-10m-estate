"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_broker_document_by_treaty_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_document_by_port_of_discharge(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_document_by_port_of_discharge_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_document_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker document reverses for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_broker_document_by_treaty_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_document_by_treaty_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_document_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker document archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_broker_document_by_port_of_discharge_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_document_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker document reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_broker_document_by_port_of_discharge_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_document_by_treaty_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_document_by_port_of_discharge_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_document_by_treaty_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_document_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker document re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



"""report.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_marine_payment_by_port_of_discharge(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_payment_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_payment_by_port_of_discharge_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_payment_by_port_of_discharge_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_payment_by_port_of_discharge_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_payment_by_gross_weight_kg(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_payment_by_port_of_discharge_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_payment_by_gross_weight_kg_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_payment_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine payment screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_payment_by_gross_weight_kg_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_payment_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine payment reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



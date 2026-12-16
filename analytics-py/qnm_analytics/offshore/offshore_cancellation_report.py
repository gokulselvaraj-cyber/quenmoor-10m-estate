"""report.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_offshore_cancellation_by_port_of_discharge(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_cancellation_by_offshore_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_cancellation_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore cancellation validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_cancellation_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore cancellation loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_cancellation_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore cancellation re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_offshore_cancellation_by_peril_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_cancellation_by_peril_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_cancellation_by_peril_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_cancellation_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore cancellation recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_offshore_cancellation_by_peril_code_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_cancellation_by_peril_code_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_cancellation_by_port_of_discharge_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_cancellation_by_offshore_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_cancellation_by_port_of_discharge_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_cancellation_by_port_of_discharge_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_cancellation_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore cancellation loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



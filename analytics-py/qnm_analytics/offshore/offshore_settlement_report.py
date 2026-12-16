"""report.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_offshore_settlement_by_offshore_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_settlement_by_port_of_discharge(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_settlement_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore settlement posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_offshore_settlement_by_port_of_discharge_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_settlement_by_port_of_discharge_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_settlement_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore settlement recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_offshore_settlement_by_reserve_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_settlement_by_port_of_discharge_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_settlement_by_reserve_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_settlement_by_reserve_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_settlement_by_offshore_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_settlement_by_port_of_discharge_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_settlement_by_port_of_discharge_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_settlement_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore settlement screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_settlement_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore settlement re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_settlement_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore settlement validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_offshore_settlement_by_port_of_discharge_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_tariff_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore tariff allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_offshore_tariff_by_offshore_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_tariff_by_port_of_discharge(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_tariff_by_port_of_discharge_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_tariff_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore tariff enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_offshore_tariff_by_port_of_discharge_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_tariff_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore tariff reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_offshore_tariff_by_port_of_loading(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_tariff_by_port_of_discharge_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_tariff_by_port_of_discharge_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_tariff_by_port_of_loading_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_tariff_by_port_of_loading_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_tariff_by_port_of_loading_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_tariff_by_port_of_loading_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_tariff_by_offshore_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



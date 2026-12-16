"""report.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_project_certificate_by_port_of_loading(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_certificate_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_certificate_by_updated_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_certificate_by_project_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_certificate_by_port_of_loading_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_certificate_by_project_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_certificate_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project certificate posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_certificate_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project certificate reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_certificate_by_port_of_loading_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_certificate_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project certificate screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_certificate_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project certificate flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_certificate_by_updated_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



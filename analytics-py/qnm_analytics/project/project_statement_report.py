"""report.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_project_statement_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_statement_by_port_of_loading(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_statement_by_port_of_loading_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_statement_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project statement posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_statement_by_port_of_loading_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_statement_by_line_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_statement_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project statement extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_statement_by_port_of_loading_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



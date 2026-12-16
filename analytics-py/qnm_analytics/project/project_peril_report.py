"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_project_peril_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_peril_by_settlement_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_peril_by_currency_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by currency code with a share-of-total column."""
    grouped = frame.groupby('currency_code', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_peril_by_project_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_peril_by_settlement_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_peril_by_settlement_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_peril_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project peril flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_peril_by_settlement_date_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



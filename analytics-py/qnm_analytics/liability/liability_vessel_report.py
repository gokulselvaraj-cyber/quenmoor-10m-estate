"""report.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_vessel_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability vessel reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_liability_vessel_by_status_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_vessel_by_status_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_vessel_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_vessel_by_vessel_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_vessel_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_vessel_by_liability_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_vessel_by_vessel_name_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



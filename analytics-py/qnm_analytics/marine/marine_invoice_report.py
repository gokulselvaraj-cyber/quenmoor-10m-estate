"""report.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_marine_invoice_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_invoice_by_marine_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_invoice_by_marine_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_invoice_by_container_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_invoice_by_container_count_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_invoice_by_container_count_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by container count with a share-of-total column."""
    grouped = frame.groupby('container_count', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_invoice_by_marine_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_invoice_by_marine_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



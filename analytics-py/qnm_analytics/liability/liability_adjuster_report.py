"""report.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_adjuster_within_limit_13(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability adjuster loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_liability_adjuster_by_lien_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_adjuster_by_lien_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_adjuster_by_lien_flag_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_adjuster_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_adjuster_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_adjuster_by_voyage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_hull_accumulation_by_vessel_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_accumulation_by_vessel_name_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_accumulation_by_insured_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_accumulation_by_vessel_name_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_accumulation_by_insured_name_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_accumulation_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull accumulation loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_hull_accumulation_by_vessel_name_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



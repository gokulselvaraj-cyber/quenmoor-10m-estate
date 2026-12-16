"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_cession_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine cession reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_marine_cession_by_created_by(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_cession_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine cession extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_marine_cession_by_line_count(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_cession_by_line_count_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_cession_by_line_count_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_cession_by_created_by_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_cession_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_cession_by_created_by_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_cession_by_line_count_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_cession_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine cession screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_cession_by_marine_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_cession_by_marine_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_cession_by_line_count_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by line count with a share-of-total column."""
    grouped = frame.groupby('line_count', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_cession_by_marine_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



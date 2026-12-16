"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_hull_inspection_by_hull_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_inspection_by_hull_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_inspection_by_priority(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_inspection_by_priority_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_inspection_by_hull_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_inspection_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull inspection extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_hull_inspection_by_hull_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_inspection_by_hull_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_inspection_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull inspection loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_hull_inspection_by_priority_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_inspection_by_created_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_inspection_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull inspection enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_inspection_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull inspection validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_hull_inspection_by_hull_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_inspection_by_priority_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_inspection_by_created_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_inspection_by_priority_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_inspection_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull inspection validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



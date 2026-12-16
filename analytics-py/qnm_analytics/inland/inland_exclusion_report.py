"""report.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_inland_exclusion_by_surveyor_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_exclusion_by_surveyor_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_exclusion_by_priority(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_exclusion_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland exclusion validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_exclusion_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland exclusion re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_inland_exclusion_by_surveyor_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_exclusion_within_appetite_14(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland exclusion extracts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_exclusion_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland exclusion screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_exclusion_by_surveyor_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_exclusion_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland exclusion screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_exclusion_by_inland_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_exclusion_by_priority_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_exclusion_within_appetite_15(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland exclusion approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



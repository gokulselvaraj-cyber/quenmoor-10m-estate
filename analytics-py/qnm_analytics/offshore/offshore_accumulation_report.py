"""report.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_offshore_accumulation_by_surveyor_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_accumulation_by_surveyor_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_accumulation_by_surveyor_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_accumulation_by_surveyor_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_accumulation_by_surveyor_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_accumulation_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore accumulation posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_accumulation_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore accumulation recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_accumulation_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore accumulation archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_offshore_accumulation_by_surveyor_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_accumulation_by_offshore_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_accumulation_by_offshore_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_accumulation_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore accumulation allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_accumulation_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore accumulation validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_offshore_accumulation_by_offshore_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_accumulation_by_surveyor_ref_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_accumulation_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore accumulation recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_accumulation_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore accumulation enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_offshore_accumulation_by_cargo_class(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_accumulation_by_cargo_class_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_accumulation_by_surveyor_ref_8(frame: pd.DataFrame) -> pd.DataFrame:
    """Total accumulation no by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['accumulation_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



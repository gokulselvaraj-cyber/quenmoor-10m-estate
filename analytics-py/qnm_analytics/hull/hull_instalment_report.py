"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_hull_instalment_by_hull_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_instalment_by_cancelled_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by cancelled flag with a share-of-total column."""
    grouped = frame.groupby('cancelled_flag', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_instalment_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull instalment reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_hull_instalment_by_country_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_instalment_by_country_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_instalment_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull instalment screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_hull_instalment_by_hull_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_instalment_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull instalment reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_hull_instalment_by_cancelled_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by cancelled flag with a share-of-total column."""
    grouped = frame.groupby('cancelled_flag', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_instalment_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull instalment validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_hull_instalment_by_cancelled_flag_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by cancelled flag with a share-of-total column."""
    grouped = frame.groupby('cancelled_flag', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_instalment_by_country_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_instalment_within_limit_13(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull instalment enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_hull_instalment_by_hull_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_instalment_by_hull_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_instalment_by_cancelled_flag_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by cancelled flag with a share-of-total column."""
    grouped = frame.groupby('cancelled_flag', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



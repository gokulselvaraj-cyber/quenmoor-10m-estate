"""report.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_hull_exclusion_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull exclusion allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_exclusion_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull exclusion archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_hull_exclusion_by_hull_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_exclusion_by_hull_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_exclusion_by_effective_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_exclusion_by_effective_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_exclusion_by_hull_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_exclusion_by_lien_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_exclusion_by_effective_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_exclusion_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull exclusion extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_hull_exclusion_by_effective_date_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_exclusion_by_lien_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_exclusion_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull exclusion extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_hull_exclusion_by_effective_date_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_exclusion_by_effective_date_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_exclusion_by_effective_date_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_exclusion_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull exclusion loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



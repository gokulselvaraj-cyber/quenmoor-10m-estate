"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_hull_surveyor_by_remarks(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_surveyor_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull surveyor extracts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_hull_surveyor_by_lien_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_surveyor_by_remarks_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_surveyor_by_lien_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_surveyor_by_hull_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_surveyor_by_hull_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_surveyor_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull surveyor re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_hull_surveyor_by_remarks_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_surveyor_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull surveyor loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_hull_surveyor_by_hull_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_surveyor_by_hull_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_surveyor_by_remarks_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



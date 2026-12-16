"""report.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_referral_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project referral archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_referral_by_surveyor_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total referral no by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['referral_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_referral_by_surveyor_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total referral no by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['referral_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_referral_by_surveyor_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total referral no by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['referral_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_referral_by_surveyor_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total referral no by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['referral_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_referral_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total referral no by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['referral_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_referral_by_project_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total referral no by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['referral_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_referral_by_treaty_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total referral no by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['referral_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_referral_by_project_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total referral no by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['referral_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_referral_by_treaty_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total referral no by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['referral_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_referral_by_surveyor_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total referral no by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['referral_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



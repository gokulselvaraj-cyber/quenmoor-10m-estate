"""report.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_offshore_retrocession_by_approved_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_retrocession_by_lien_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_retrocession_by_lien_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_retrocession_by_approved_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_retrocession_by_approved_flag_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_retrocession_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore retrocession loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_offshore_retrocession_by_lien_flag_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_retrocession_by_approved_flag_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_retrocession_by_offshore_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_retrocession_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore retrocession re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_offshore_retrocession_by_offshore_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_retrocession_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore retrocession re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_offshore_retrocession_by_offshore_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_retrocession_by_offshore_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_retrocession_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore retrocession archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_offshore_retrocession_by_approved_flag_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_retrocession_by_approved_flag_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_retrocession_by_offshore_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



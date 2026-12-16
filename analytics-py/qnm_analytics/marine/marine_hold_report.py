"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_marine_hold_by_peril_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_hold_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_hold_by_peril_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_hold_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine hold recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_marine_hold_by_marine_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_hold_by_peril_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_hold_by_marine_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_hold_by_marine_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_hold_by_surveyor_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_hold_by_peril_code_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_hold_by_surveyor_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_hold_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine hold enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_marine_hold_by_peril_code_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_hold_by_peril_code_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_hold_by_surveyor_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_hold_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine hold screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_hold_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine hold allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



"""report.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_inland_endorsement_by_net_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_endorsement_by_created_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_endorsement_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland endorsement posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_inland_endorsement_by_created_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_endorsement_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland endorsement re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_inland_endorsement_by_net_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_endorsement_by_inland_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_endorsement_by_inland_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_endorsement_by_inland_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_endorsement_by_created_ts_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_endorsement_by_net_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_endorsement_by_inland_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_endorsement_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland endorsement allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_endorsement_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland endorsement extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



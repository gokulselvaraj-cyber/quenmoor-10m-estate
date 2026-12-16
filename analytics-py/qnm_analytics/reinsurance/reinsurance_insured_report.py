"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_insured_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance insured reverses once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_insured_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance insured reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_reinsurance_insured_by_net_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_insured_by_reinsurance_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_insured_by_net_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_insured_by_surveyor_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_insured_by_surveyor_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_insured_by_reinsurance_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_insured_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance insured validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_reinsurance_insured_by_net_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



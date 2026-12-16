"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_adjuster_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage adjuster loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_adjuster_by_lien_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_adjuster_by_port_of_loading(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_adjuster_by_storage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_adjuster_by_port_of_loading_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_adjuster_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage adjuster enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_storage_adjuster_by_lien_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_adjuster_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage adjuster flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_adjuster_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage adjuster reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_storage_adjuster_by_lien_flag_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_adjuster_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage adjuster loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_adjuster_by_port_of_loading_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_adjuster_by_port_of_loading_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_adjuster_by_lien_flag_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_adjuster_by_storage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_adjuster_by_port_of_loading_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_adjuster_by_storage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



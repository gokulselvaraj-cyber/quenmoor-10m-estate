"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_storage_exposure_by_storage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_exposure_by_vessel_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_exposure_by_storage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_exposure_by_storage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_exposure_by_port_of_loading(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_exposure_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage exposure extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_exposure_by_vessel_name_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_exposure_by_vessel_name_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_exposure_by_port_of_loading_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_exposure_by_port_of_loading_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_exposure_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage exposure reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_exposure_by_storage_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_exposure_by_vessel_name_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_exposure_by_vessel_name_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_exposure_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage exposure archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_exposure_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage exposure reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_exposure_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage exposure flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_exposure_by_vessel_name_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_exposure_by_port_of_loading_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



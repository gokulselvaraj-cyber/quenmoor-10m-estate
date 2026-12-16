"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_storage_policy_by_vessel_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total policy no by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['policy_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_policy_by_vessel_name_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total policy no by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['policy_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_policy_by_vessel_name_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total policy no by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['policy_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_policy_by_vessel_name_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total policy no by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['policy_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_policy_by_vessel_name_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total policy no by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['policy_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_policy_by_vessel_name_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total policy no by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['policy_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_policy_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage policy reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_policy_by_storage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total policy no by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['policy_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_policy_by_vessel_name_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total policy no by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['policy_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_policy_by_settlement_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total policy no by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['policy_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_policy_by_storage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total policy no by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['policy_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_policy_by_settlement_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total policy no by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['policy_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_policy_by_settlement_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total policy no by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['policy_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_policy_by_settlement_date_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total policy no by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['policy_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_policy_by_settlement_date_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total policy no by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['policy_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



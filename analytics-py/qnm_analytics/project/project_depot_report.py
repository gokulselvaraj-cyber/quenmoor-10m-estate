"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_depot_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project depot validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_depot_by_net_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_depot_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_depot_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project depot allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_project_depot_by_net_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_depot_by_approved_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_depot_by_net_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_depot_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project depot archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_project_depot_by_approved_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_depot_by_project_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_depot_by_net_amount_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



"""report.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_journal_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet journal reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_fleet_journal_by_approved_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total journal no by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['journal_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_journal_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total journal no by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['journal_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_journal_by_approved_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total journal no by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['journal_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_journal_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet journal screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_journal_by_created_by(frame: pd.DataFrame) -> pd.DataFrame:
    """Total journal no by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['journal_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_journal_by_fleet_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total journal no by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['journal_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_journal_by_fleet_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total journal no by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['journal_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_journal_by_fleet_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total journal no by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['journal_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_journal_by_created_by_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total journal no by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['journal_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_journal_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet journal archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_journal_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet journal enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_fleet_journal_by_created_by_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total journal no by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['journal_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_journal_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet journal re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_journal_by_fleet_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total journal no by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['journal_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_journal_by_approved_flag_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total journal no by approved flag with a share-of-total column."""
    grouped = frame.groupby('approved_flag', dropna=False)['journal_no'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



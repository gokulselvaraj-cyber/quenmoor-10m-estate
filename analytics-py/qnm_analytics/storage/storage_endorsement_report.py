"""report.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_storage_endorsement_by_lien_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_endorsement_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage endorsement validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_endorsement_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage endorsement reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_endorsement_by_lien_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_endorsement_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage endorsement approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_endorsement_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage endorsement reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_endorsement_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage endorsement allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_endorsement_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage endorsement posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_endorsement_by_lien_flag_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_endorsement_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage endorsement validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_storage_endorsement_by_lien_flag_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_endorsement_by_lien_flag_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_endorsement_by_currency_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by currency code with a share-of-total column."""
    grouped = frame.groupby('currency_code', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_endorsement_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage endorsement allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_storage_endorsement_by_lien_flag_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_offshore_manifest_by_offshore_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_manifest_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore manifest reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_manifest_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore manifest reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_offshore_manifest_by_lien_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_manifest_by_offshore_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_manifest_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore manifest extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_offshore_manifest_by_surveyor_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_manifest_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore manifest loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_offshore_manifest_by_lien_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



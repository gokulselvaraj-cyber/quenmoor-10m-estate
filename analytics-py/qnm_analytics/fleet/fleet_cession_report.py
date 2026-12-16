"""report.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_fleet_cession_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_cession_by_gross_weight_kg(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_cession_by_gross_weight_kg_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_cession_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet cession posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_cession_by_cancelled_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by cancelled flag with a share-of-total column."""
    grouped = frame.groupby('cancelled_flag', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_cession_by_cancelled_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by cancelled flag with a share-of-total column."""
    grouped = frame.groupby('cancelled_flag', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_cession_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet cession enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_cession_by_cancelled_flag_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by cancelled flag with a share-of-total column."""
    grouped = frame.groupby('cancelled_flag', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



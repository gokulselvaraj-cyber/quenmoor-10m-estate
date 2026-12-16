"""report.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_transit_ledger_by_remarks(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_ledger_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit ledger reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_ledger_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit ledger enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_ledger_by_remarks_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_ledger_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_ledger_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_ledger_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_ledger_by_broker_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_ledger_by_broker_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_ledger_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit ledger flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_transit_ledger_by_broker_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



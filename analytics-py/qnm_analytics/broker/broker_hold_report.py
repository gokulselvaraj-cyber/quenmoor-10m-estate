"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_broker_hold_by_voyage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_hold_by_tax_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_hold_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_hold_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_hold_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker hold allocates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_broker_hold_by_voyage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_hold_by_voyage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_hold_by_tax_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_hold_by_voyage_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_hold_by_voyage_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_hold_by_broker_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_hold_by_voyage_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_hold_by_broker_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



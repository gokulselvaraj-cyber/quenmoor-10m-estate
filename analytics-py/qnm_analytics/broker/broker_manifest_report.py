"""report.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_broker_manifest_by_gross_weight_kg(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_manifest_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker manifest archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_manifest_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker manifest validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_manifest_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker manifest validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_broker_manifest_by_voyage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_manifest_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_manifest_by_voyage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_manifest_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker manifest posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_manifest_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker manifest flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_manifest_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker manifest validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_broker_manifest_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_manifest_by_broker_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_manifest_by_voyage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_manifest_by_gross_weight_kg_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_manifest_by_broker_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_manifest_by_gross_weight_kg_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_manifest_by_voyage_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



"""report.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_port_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore port posts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_port_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore port validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_offshore_port_by_surveyor_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_port_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_port_by_surveyor_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_port_by_offshore_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_port_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_port_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore port re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_offshore_port_by_offshore_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_port_by_broker_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_port_by_offshore_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_port_by_broker_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_port_by_broker_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_port_by_surveyor_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by surveyor ref with a share-of-total column."""
    grouped = frame.groupby('surveyor_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_port_within_tolerance_13(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore port approves for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_port_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore port enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_offshore_port_by_offshore_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_port_within_tolerance_14(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore port validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_offshore_port_by_broker_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_port_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore port reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



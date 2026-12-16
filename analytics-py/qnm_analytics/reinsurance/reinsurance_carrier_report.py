"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_reinsurance_carrier_by_remarks(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_carrier_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance carrier reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_reinsurance_carrier_by_treaty_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_carrier_by_treaty_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_carrier_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance carrier reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_carrier_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance carrier reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_carrier_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance carrier re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_reinsurance_carrier_by_remarks_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_carrier_by_remarks_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_carrier_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance carrier reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_carrier_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance carrier allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_reinsurance_carrier_by_reinsurance_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_carrier_by_reinsurance_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_carrier_by_reinsurance_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



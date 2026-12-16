"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_transit_recovery_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_recovery_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_recovery_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit recovery loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_recovery_by_insured_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_recovery_by_transit_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_recovery_by_transit_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_recovery_by_transit_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_recovery_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_recovery_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit recovery re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_recovery_by_insured_name_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_recovery_by_broker_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_recovery_by_transit_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_recovery_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit recovery validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_recovery_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit recovery extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_recovery_by_transit_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_recovery_by_transit_ref_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_recovery_by_insured_name_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_recovery_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit recovery reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_transit_recovery_by_insured_name_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



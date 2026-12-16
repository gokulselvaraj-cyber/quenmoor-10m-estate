"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_storage_incident_by_storage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_incident_by_insured_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_incident_by_tax_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_incident_by_insured_name_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_incident_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage incident approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_storage_incident_by_tax_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_incident_by_storage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_incident_by_storage_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_incident_by_storage_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_incident_by_tax_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_storage_incident_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage incident extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_incident_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage incident reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_incident_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage incident extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_storage_incident_by_storage_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by storage ref with a share-of-total column."""
    grouped = frame.groupby('storage_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_storage_incident_by_insured_name_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



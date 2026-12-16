"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_reinsurance_manifest_by_contact_email(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_manifest_by_reinsurance_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_manifest_by_priority(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_manifest_by_contact_email_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_manifest_by_reinsurance_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_manifest_within_appetite_12(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance manifest loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_reinsurance_manifest_by_contact_email_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_manifest_within_appetite_13(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance manifest screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_manifest_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance manifest archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



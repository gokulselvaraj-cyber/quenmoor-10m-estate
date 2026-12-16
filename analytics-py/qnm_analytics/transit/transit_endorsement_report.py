"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_endorsement_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit endorsement re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_endorsement_by_contact_email(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_endorsement_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_endorsement_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit endorsement flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_endorsement_by_transit_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_endorsement_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit endorsement loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_endorsement_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit endorsement screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_endorsement_by_contact_email_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



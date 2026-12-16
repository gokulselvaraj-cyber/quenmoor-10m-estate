"""report.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_certificate_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine certificate screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_certificate_by_expiry_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_certificate_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine certificate enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_marine_certificate_by_expiry_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_certificate_by_remarks(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_certificate_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine certificate loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_certificate_by_expiry_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_certificate_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_certificate_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine certificate posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_certificate_by_marine_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_certificate_by_expiry_date_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_certificate_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine certificate extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_marine_certificate_by_remarks_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_certificate_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine certificate screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



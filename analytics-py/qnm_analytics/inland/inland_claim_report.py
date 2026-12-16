"""report.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_inland_claim_by_effective_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_claim_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland claim allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_claim_by_inland_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_claim_by_inland_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_claim_within_tolerance_13(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland claim flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_claim_by_inland_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_claim_by_created_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_claim_by_inland_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_claim_by_effective_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_claim_by_inland_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_claim_within_tolerance_14(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland claim extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_claim_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland claim reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_claim_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland claim approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_claim_within_tolerance_15(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland claim flags ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



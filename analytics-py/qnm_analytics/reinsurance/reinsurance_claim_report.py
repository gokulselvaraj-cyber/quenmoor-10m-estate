"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_reinsurance_claim_by_reinsurance_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_claim_by_cargo_class(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_claim_by_cargo_class_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_claim_by_expiry_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_claim_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance claim validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_claim_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance claim screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



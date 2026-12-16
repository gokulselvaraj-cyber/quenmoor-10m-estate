"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_accumulation_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland accumulation loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_accumulation_by_voyage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_accumulation_by_gross_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_accumulation_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland accumulation loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_accumulation_by_gross_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_accumulation_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland accumulation re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



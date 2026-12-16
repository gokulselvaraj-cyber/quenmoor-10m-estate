"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_bordereau_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo bordereau reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_cargo_bordereau_by_status_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_bordereau_by_cargo_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_bordereau_by_deductible_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_bordereau_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo bordereau posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_cargo_bordereau_by_status_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



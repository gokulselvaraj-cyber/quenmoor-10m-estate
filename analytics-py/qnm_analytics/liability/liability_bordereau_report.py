"""report.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_liability_bordereau_by_contact_email(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_bordereau_by_liability_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_bordereau_by_expiry_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_bordereau_by_expiry_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_bordereau_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability bordereau recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_liability_bordereau_by_expiry_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_liability_bordereau_by_liability_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by liability ref with a share-of-total column."""
    grouped = frame.groupby('liability_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_liability_bordereau_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability bordereau recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



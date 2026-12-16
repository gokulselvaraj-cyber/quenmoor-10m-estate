"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_inland_slip_by_tax_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_slip_by_net_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by net amount with a share-of-total column."""
    grouped = frame.groupby('net_amount', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_slip_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland slip reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_slip_by_inland_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_slip_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland slip reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_slip_by_tax_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_slip_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland slip loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_slip_by_inland_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_slip_by_inland_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



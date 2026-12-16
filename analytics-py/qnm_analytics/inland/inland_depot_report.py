"""report.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_inland_depot_by_gross_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_depot_by_gross_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_depot_by_inland_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_depot_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland depot archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_depot_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland depot approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_depot_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland depot loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_depot_by_inland_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



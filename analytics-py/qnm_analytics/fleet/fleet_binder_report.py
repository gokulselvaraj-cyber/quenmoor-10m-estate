"""report.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_binder_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet binder allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_fleet_binder_by_quantity(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_binder_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet binder extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_binder_by_quantity_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_binder_by_quantity_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_binder_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_binder_by_settlement_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_binder_by_quantity_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by quantity with a share-of-total column."""
    grouped = frame.groupby('quantity', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



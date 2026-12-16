"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_transit_settlement_by_remarks(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_settlement_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_settlement_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit settlement approves once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_settlement_by_deductible_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_settlement_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit settlement reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_settlement_by_deductible_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_settlement_by_remarks_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_settlement_by_deductible_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_settlement_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit settlement archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_settlement_by_transit_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_settlement_by_remarks_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_settlement_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit settlement enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_settlement_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit settlement posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_transit_settlement_by_deductible_amount_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



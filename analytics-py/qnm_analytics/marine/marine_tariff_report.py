"""report.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_tariff_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine tariff enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_tariff_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_tariff_by_gross_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_tariff_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine tariff approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_marine_tariff_by_gross_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_tariff_by_deductible_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_tariff_by_marine_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_tariff_by_gross_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by gross amount with a share-of-total column."""
    grouped = frame.groupby('gross_amount', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



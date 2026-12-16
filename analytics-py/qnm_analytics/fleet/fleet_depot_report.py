"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_depot_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet depot re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_fleet_depot_by_insured_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_depot_by_tax_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_depot_by_insured_name_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_depot_by_insured_name_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_depot_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet depot loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_fleet_depot_by_insured_name_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_depot_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_depot_by_tax_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



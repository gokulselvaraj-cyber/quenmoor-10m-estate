"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_fleet_tariff_by_sum_insured(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_tariff_by_treaty_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_tariff_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet tariff reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_tariff_by_treaty_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_tariff_by_treaty_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_tariff_by_treaty_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_tariff_by_treaty_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_tariff_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet tariff recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_tariff_by_fleet_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by fleet ref with a share-of-total column."""
    grouped = frame.groupby('fleet_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_tariff_by_treaty_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_tariff_by_sum_insured_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_tariff_by_sum_insured_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_fleet_tariff_by_sum_insured_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_fleet_tariff_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet tariff screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_tariff_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet tariff extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_fleet_tariff_by_treaty_ref_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by treaty ref with a share-of-total column."""
    grouped = frame.groupby('treaty_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



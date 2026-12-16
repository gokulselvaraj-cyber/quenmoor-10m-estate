"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_reinsurance_hold_by_cargo_class(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_hold_by_reinsurance_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_hold_by_cargo_class_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_hold_by_cargo_class_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_hold_by_country_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_hold_by_cargo_class_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_hold_by_country_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_hold_by_country_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_hold_by_cargo_class_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_hold_by_country_code_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_hold_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance hold validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_hold_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance hold archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_reinsurance_hold_by_cargo_class_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_hold_by_country_code_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_hold_by_cargo_class_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_hold_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance hold re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_hold_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance hold enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_reinsurance_hold_by_country_code_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_hold_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance hold flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_reinsurance_hold_by_country_code_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



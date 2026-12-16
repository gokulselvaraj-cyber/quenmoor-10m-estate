"""report.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_certificate_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit certificate reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_transit_certificate_by_status_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_certificate_by_country_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_certificate_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit certificate loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_transit_certificate_by_country_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_certificate_by_transit_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_certificate_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit certificate enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_certificate_by_transit_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by transit ref with a share-of-total column."""
    grouped = frame.groupby('transit_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_certificate_by_status_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_certificate_by_country_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_certificate_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit certificate reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_transit_certificate_by_country_code_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_certificate_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit certificate loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_transit_certificate_by_country_code_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_certificate_by_country_code_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_transit_certificate_within_limit_13(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit certificate re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_transit_certificate_by_status_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_certificate_by_country_code_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_certificate_by_status_code_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by status code with a share-of-total column."""
    grouped = frame.groupby('status_code', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_transit_certificate_by_country_code_8(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



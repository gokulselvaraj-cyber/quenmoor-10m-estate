"""report.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_marine_surveyor_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_surveyor_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine surveyor screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_marine_surveyor_by_marine_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_surveyor_by_country_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_surveyor_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine surveyor reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_marine_surveyor_by_country_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_surveyor_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine surveyor recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_marine_surveyor_by_marine_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_surveyor_by_effective_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_surveyor_by_country_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_surveyor_by_effective_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_surveyor_by_effective_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by effective date with a share-of-total column."""
    grouped = frame.groupby('effective_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



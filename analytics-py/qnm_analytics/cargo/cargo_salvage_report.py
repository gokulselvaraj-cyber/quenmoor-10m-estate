"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_cargo_salvage_by_reserve_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_salvage_by_country_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_salvage_by_country_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_salvage_by_country_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_salvage_by_country_code_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_salvage_by_reserve_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_salvage_by_country_code_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_salvage_by_country_code_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_salvage_by_country_code_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



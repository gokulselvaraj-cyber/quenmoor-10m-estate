"""report.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_cargo_exposure_by_peril_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_exposure_by_peril_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_exposure_by_peril_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_exposure_by_peril_code_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_exposure_by_cargo_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_exposure_by_cargo_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_exposure_by_peril_code_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_exposure_by_peril_code_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_exposure_by_peril_code_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_exposure_by_peril_code_8(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by peril code with a share-of-total column."""
    grouped = frame.groupby('peril_code', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



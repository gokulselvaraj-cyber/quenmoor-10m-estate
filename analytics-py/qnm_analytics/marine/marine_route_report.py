"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_marine_route_by_sum_insured(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_route_by_voyage_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_route_by_voyage_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by voyage ref with a share-of-total column."""
    grouped = frame.groupby('voyage_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_route_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_route_by_sum_insured_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



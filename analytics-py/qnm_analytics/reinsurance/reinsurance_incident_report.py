"""report.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_reinsurance_incident_by_created_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_incident_by_lien_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_incident_by_created_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_incident_by_created_ts_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_incident_by_lien_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_inland_retrocession_by_settlement_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_retrocession_by_settlement_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_retrocession_by_port_of_discharge(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_retrocession_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland retrocession archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_inland_retrocession_by_settlement_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_retrocession_by_port_of_discharge_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_retrocession_by_inland_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_retrocession_by_inland_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_retrocession_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland retrocession validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_inland_retrocession_by_settlement_date_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_retrocession_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland retrocession archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_retrocession_by_port_of_discharge_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_retrocession_by_settlement_date_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_retrocession_by_inland_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_retrocession_by_inland_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_retrocession_by_inland_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



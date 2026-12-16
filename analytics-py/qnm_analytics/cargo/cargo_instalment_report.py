"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_instalment_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo instalment validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_cargo_instalment_by_cargo_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_instalment_by_cancelled_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by cancelled flag with a share-of-total column."""
    grouped = frame.groupby('cancelled_flag', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_instalment_by_cargo_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_instalment_by_cargo_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_instalment_by_cargo_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_instalment_by_cancelled_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by cancelled flag with a share-of-total column."""
    grouped = frame.groupby('cancelled_flag', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_instalment_by_cargo_class(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_instalment_by_cancelled_flag_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by cancelled flag with a share-of-total column."""
    grouped = frame.groupby('cancelled_flag', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_instalment_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo instalment reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



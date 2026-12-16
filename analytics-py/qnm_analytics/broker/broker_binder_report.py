"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_broker_binder_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_binder_by_currency_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by currency code with a share-of-total column."""
    grouped = frame.groupby('currency_code', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_binder_by_reserve_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_binder_by_currency_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by currency code with a share-of-total column."""
    grouped = frame.groupby('currency_code', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_binder_by_currency_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by currency code with a share-of-total column."""
    grouped = frame.groupby('currency_code', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_binder_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker binder archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



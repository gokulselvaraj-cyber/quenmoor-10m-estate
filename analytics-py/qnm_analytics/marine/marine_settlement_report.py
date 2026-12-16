"""report.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_marine_settlement_by_expiry_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by expiry date with a share-of-total column."""
    grouped = frame.groupby('expiry_date', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_settlement_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_settlement_by_marine_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_settlement_by_marine_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_settlement_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine settlement re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_marine_settlement_by_deductible_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_settlement_by_marine_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



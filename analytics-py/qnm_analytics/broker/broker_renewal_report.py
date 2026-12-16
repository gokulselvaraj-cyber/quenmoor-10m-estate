"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_broker_renewal_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_renewal_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker renewal enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_renewal_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker renewal posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_broker_renewal_by_deductible_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_renewal_by_deductible_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_renewal_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker renewal validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_broker_renewal_by_deductible_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_renewal_by_country_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_renewal_by_deductible_amount_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



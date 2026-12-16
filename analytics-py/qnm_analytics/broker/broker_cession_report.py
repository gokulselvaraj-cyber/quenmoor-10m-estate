"""report.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_broker_cession_by_deductible_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_cession_by_remarks(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_cession_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_cession_by_remarks_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_cession_by_remarks_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_cession_by_deductible_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_cession_by_remarks_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_cession_by_deductible_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_cession_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker cession reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_broker_cession_by_remarks_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_cession_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker cession approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_broker_cession_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_cession_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker cession posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_cession_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker cession reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



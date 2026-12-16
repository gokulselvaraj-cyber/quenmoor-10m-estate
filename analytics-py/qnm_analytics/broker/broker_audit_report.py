"""report.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_broker_audit_by_country_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_audit_by_country_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_audit_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker audit approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_broker_audit_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_audit_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker audit enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_audit_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker audit validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_audit_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker audit recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_broker_audit_by_country_code_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_audit_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker audit loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_broker_audit_by_country_code_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_audit_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_audit_by_country_code_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by country code with a share-of-total column."""
    grouped = frame.groupby('country_code', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



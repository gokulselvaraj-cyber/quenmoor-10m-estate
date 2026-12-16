"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_broker_surveyor_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_surveyor_by_gross_weight_kg(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_surveyor_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_surveyor_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker surveyor approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_broker_surveyor_by_gross_weight_kg_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_surveyor_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker surveyor loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_broker_surveyor_by_gross_weight_kg_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_surveyor_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker surveyor enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_broker_surveyor_by_rate_pct(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_surveyor_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker surveyor re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_broker_surveyor_by_gross_weight_kg_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_broker_surveyor_by_rate_pct_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by rate pct with a share-of-total column."""
    grouped = frame.groupby('rate_pct', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_broker_surveyor_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker surveyor recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_surveyor_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker surveyor reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_broker_surveyor_by_gross_weight_kg_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



"""report.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_marine_clause_by_port_of_loading(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_clause_by_port_of_loading_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_clause_by_created_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_clause_by_marine_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_clause_by_created_ts_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_clause_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine clause reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_marine_clause_by_marine_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_clause_by_marine_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_clause_by_created_ts_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_clause_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine clause posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_clause_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine clause re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_marine_clause_by_marine_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by marine ref with a share-of-total column."""
    grouped = frame.groupby('marine_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_clause_by_created_ts_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_clause_by_created_ts_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_marine_clause_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine clause extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_clause_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine clause archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_marine_clause_by_created_ts_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_clause_by_created_ts_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_clause_by_port_of_loading_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_marine_clause_by_created_ts_8(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by created ts with a share-of-total column."""
    grouped = frame.groupby('created_ts', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



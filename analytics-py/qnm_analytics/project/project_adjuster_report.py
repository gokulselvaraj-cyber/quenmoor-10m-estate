"""report.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_project_adjuster_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_adjuster_by_insured_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_adjuster_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project adjuster approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_adjuster_by_port_of_loading(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_adjuster_by_insured_name_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_adjuster_by_port_of_loading_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_adjuster_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project adjuster posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_adjuster_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project adjuster enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_adjuster_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project adjuster archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_adjuster_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project adjuster posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_project_adjuster_by_insured_name_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_adjuster_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project adjuster approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_adjuster_by_insured_name_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_adjuster_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project adjuster re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_adjuster_by_insured_name_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_adjuster_by_port_of_loading_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by port of loading with a share-of-total column."""
    grouped = frame.groupby('port_of_loading', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_adjuster_by_insured_name_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_adjuster_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project adjuster loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_adjuster_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project adjuster enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_adjuster_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project adjuster recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



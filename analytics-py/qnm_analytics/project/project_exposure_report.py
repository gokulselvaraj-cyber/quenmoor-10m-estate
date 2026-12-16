"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_exposure_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project exposure extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_exposure_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project exposure reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_exposure_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project exposure loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_project_exposure_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_exposure_by_currency_code(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by currency code with a share-of-total column."""
    grouped = frame.groupby('currency_code', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_exposure_by_project_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_exposure_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project exposure allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_exposure_by_gross_weight_kg(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_exposure_by_project_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_exposure_by_project_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_exposure_by_project_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_exposure_by_gross_weight_kg_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by gross weight kg with a share-of-total column."""
    grouped = frame.groupby('gross_weight_kg', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_exposure_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project exposure screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_exposure_by_project_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_exposure_by_project_ref_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_exposure_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project exposure extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_project_exposure_by_currency_code_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by currency code with a share-of-total column."""
    grouped = frame.groupby('currency_code', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



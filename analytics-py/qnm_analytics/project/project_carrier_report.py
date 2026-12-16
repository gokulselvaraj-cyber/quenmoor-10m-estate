"""report.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_project_carrier_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_carrier_by_lien_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_carrier_by_deductible_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_carrier_by_deductible_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_carrier_by_lien_flag_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_carrier_by_deductible_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_carrier_by_project_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_carrier_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project carrier posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_carrier_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project carrier screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_carrier_by_deductible_amount_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_carrier_by_deductible_amount_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_carrier_by_lien_flag_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_carrier_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project carrier screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_carrier_by_project_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_carrier_by_project_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



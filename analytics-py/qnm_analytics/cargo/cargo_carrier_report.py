"""report.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_cargo_carrier_by_cargo_class(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_carrier_by_cargo_class_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_carrier_by_cargo_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_carrier_by_cargo_class_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_carrier_by_cargo_class_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_carrier_by_deductible_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_carrier_by_cargo_class_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by cargo class with a share-of-total column."""
    grouped = frame.groupby('cargo_class', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_carrier_by_cargo_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_carrier_by_cargo_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_carrier_by_deductible_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_carrier_by_cargo_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_carrier_by_deductible_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_carrier_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo carrier screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_cargo_carrier_by_deductible_amount_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by deductible amount with a share-of-total column."""
    grouped = frame.groupby('deductible_amount', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_carrier_by_cargo_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_carrier_by_cargo_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



"""report.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_cargo_shipment_by_cargo_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_shipment_by_created_by(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_shipment_by_cargo_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_shipment_by_created_by_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_shipment_by_lien_flag(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by lien flag with a share-of-total column."""
    grouped = frame.groupby('lien_flag', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_shipment_by_created_by_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_shipment_by_created_by_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_shipment_by_cargo_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_shipment_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo shipment posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_cargo_shipment_by_created_by_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_shipment_by_cargo_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_shipment_by_created_by_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_shipment_by_cargo_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_shipment_by_created_by_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_shipment_by_cargo_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_shipment_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo shipment posts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_shipment_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo shipment validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_cargo_shipment_by_created_by_8(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by created by with a share-of-total column."""
    grouped = frame.groupby('created_by', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



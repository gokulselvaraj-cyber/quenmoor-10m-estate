"""report.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_invoice_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo invoice validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_cargo_invoice_by_priority(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_invoice_by_priority_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_invoice_by_reserve_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_invoice_by_reserve_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_invoice_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo invoice loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_cargo_invoice_by_priority_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_invoice_by_priority_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_invoice_by_reserve_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_invoice_by_cargo_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_invoice_by_cargo_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_invoice_by_cargo_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_invoice_by_cargo_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by cargo ref with a share-of-total column."""
    grouped = frame.groupby('cargo_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_invoice_by_reserve_amount_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total container count by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['container_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_invoice_by_priority_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_cargo_invoice_by_priority_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_cargo_invoice_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo invoice allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_invoice_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo invoice approves for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_invoice_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo invoice screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_cargo_invoice_by_priority_7(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by priority with a share-of-total column."""
    grouped = frame.groupby('priority', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



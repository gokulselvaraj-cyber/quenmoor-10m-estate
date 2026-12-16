"""report.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_hull_ledger_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull ledger reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_hull_ledger_by_hull_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_ledger_by_sum_insured(frame: pd.DataFrame) -> pd.DataFrame:
    """Total line count by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['line_count'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_ledger_by_sum_insured_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_ledger_by_hull_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_ledger_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull ledger screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_hull_ledger_by_hull_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_ledger_by_sum_insured_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_ledger_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull ledger screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_hull_ledger_by_hull_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_ledger_by_remarks(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_ledger_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull ledger enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_hull_ledger_by_remarks_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_ledger_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull ledger loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_ledger_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull ledger recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_hull_ledger_by_remarks_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_ledger_by_remarks_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_ledger_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull ledger allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_ledger_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull ledger validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_hull_ledger_by_sum_insured_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by sum insured with a share-of-total column."""
    grouped = frame.groupby('sum_insured', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



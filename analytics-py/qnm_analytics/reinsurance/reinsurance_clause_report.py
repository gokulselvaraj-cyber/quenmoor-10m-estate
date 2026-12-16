"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_reinsurance_clause_by_reinsurance_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_clause_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance clause allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_clause_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance clause reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_reinsurance_clause_by_settlement_date(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_clause_by_settlement_date_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_clause_by_remarks(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_clause_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance clause approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_reinsurance_clause_by_reinsurance_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_clause_by_reinsurance_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total priority by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['priority'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_clause_by_settlement_date_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by settlement date with a share-of-total column."""
    grouped = frame.groupby('settlement_date', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_clause_by_remarks_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total rate pct by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['rate_pct'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_reinsurance_clause_by_remarks_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_clause_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance clause validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_reinsurance_clause_by_reinsurance_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by reinsurance ref with a share-of-total column."""
    grouped = frame.groupby('reinsurance_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_clause_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance clause allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_reinsurance_clause_by_remarks_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_reinsurance_clause_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance clause allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_clause_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance clause reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



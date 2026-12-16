"""report.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_instalment_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore instalment extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_instalment_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore instalment archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_instalment_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore instalment approves for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_instalment_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore instalment extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_offshore_instalment_by_updated_ts(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by updated ts with a share-of-total column."""
    grouped = frame.groupby('updated_ts', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_instalment_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore instalment enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_offshore_instalment_by_offshore_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross amount by offshore ref with a share-of-total column."""
    grouped = frame.groupby('offshore_ref', dropna=False)['gross_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_offshore_instalment_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore instalment validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_instalment_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore instalment validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_offshore_instalment_by_insured_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_offshore_instalment_by_insured_name_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by insured name with a share-of-total column."""
    grouped = frame.groupby('insured_name', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



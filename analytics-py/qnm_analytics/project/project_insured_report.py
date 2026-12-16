"""report.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_insured_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project insured validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_project_insured_by_tax_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_insured_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project insured validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_insured_by_tax_amount_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_insured_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project insured recalculates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_project_insured_by_port_of_discharge(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_insured_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project insured enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_project_insured_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_insured_by_project_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total net amount by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['net_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_insured_by_tax_amount_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_insured_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project insured reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_insured_by_tax_amount_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total tax amount by tax amount with a share-of-total column."""
    grouped = frame.groupby('tax_amount', dropna=False)['tax_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



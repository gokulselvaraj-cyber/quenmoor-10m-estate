"""report.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_project_claim_by_vessel_name(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_claim_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project claim recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_claim_by_project_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_claim_by_project_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_claim_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project claim allocates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_claim_by_vessel_name_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_claim_by_broker_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_claim_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project claim reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_claim_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project claim posts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_claim_by_vessel_name_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by vessel name with a share-of-total column."""
    grouped = frame.groupby('vessel_name', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_claim_by_broker_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_claim_by_project_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_claim_by_broker_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_project_claim_by_project_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_claim_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project claim flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_project_claim_by_project_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_claim_within_tolerance_13(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project claim posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_project_claim_by_broker_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total gross weight kg by broker ref with a share-of-total column."""
    grouped = frame.groupby('broker_ref', dropna=False)['gross_weight_kg'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_project_claim_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project claim extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_project_claim_by_project_ref_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by project ref with a share-of-total column."""
    grouped = frame.groupby('project_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



"""report.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_exposure_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland exposure approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_exposure_by_contact_email(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_exposure_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland exposure reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def summarise_inland_exposure_by_inland_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_exposure_by_inland_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_inland_exposure_within_appetite_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland exposure reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_inland_exposure_by_inland_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_exposure_by_reserve_amount(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by reserve amount with a share-of-total column."""
    grouped = frame.groupby('reserve_amount', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_exposure_by_inland_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_exposure_by_inland_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by inland ref with a share-of-total column."""
    grouped = frame.groupby('inland_ref', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_exposure_by_contact_email_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_inland_exposure_by_contact_email_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total reserve amount by contact email with a share-of-total column."""
    grouped = frame.groupby('contact_email', dropna=False)['reserve_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)



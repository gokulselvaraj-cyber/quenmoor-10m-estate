"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_warranty_open(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the liability warranty rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT warranty_no, liability_ref, created_by, deductible_amount, port_of_loading, reserve_amount "
        "FROM qnm.liability_warranty WHERE gross_weight_kg = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_warranty_open: %d rows', len(frame))
    return frame


def load_liability_warranty_delta(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability warranty rows for one liability ref and tidy the column types."""
    query = (
        "SELECT warranty_no, liability_ref, created_by, deductible_amount, port_of_loading, reserve_amount "
        "FROM qnm.liability_warranty WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_warranty_delta: %d rows', len(frame))
    return frame


def is_liability_warranty_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability warranty allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_warranty_period(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the liability warranty rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT warranty_no, liability_ref, created_by, deductible_amount, port_of_loading, reserve_amount "
        "FROM qnm.liability_warranty WHERE reserve_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_warranty_period: %d rows', len(frame))
    return frame


def is_liability_warranty_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability warranty flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_warranty_open_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the liability warranty rows for one port of loading and tidy the column types."""
    query = (
        "SELECT warranty_no, liability_ref, created_by, deductible_amount, port_of_loading, reserve_amount "
        "FROM qnm.liability_warranty WHERE port_of_loading = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_warranty_open_2: %d rows', len(frame))
    return frame


def load_liability_warranty_period_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the liability warranty rows for one port of loading and tidy the column types."""
    query = (
        "SELECT warranty_no, liability_ref, created_by, deductible_amount, port_of_loading, reserve_amount "
        "FROM qnm.liability_warranty WHERE port_of_loading = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_warranty_period_2: %d rows', len(frame))
    return frame



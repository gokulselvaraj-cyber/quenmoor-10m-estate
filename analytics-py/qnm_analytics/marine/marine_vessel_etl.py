"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_vessel_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine vessel archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_vessel_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine vessel archives for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_vessel_period(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine vessel rows for one marine ref and tidy the column types."""
    query = (
        "SELECT vessel_no, marine_ref, remarks, voyage_ref, container_count, gross_weight_kg "
        "FROM qnm.marine_vessel WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_vessel_period: %d rows', len(frame))
    return frame


def load_marine_vessel_open(conn, expiry_date: date) -> pd.DataFrame:
    """Read the marine vessel rows for one expiry date and tidy the column types."""
    query = (
        "SELECT vessel_no, marine_ref, remarks, voyage_ref, container_count, gross_weight_kg "
        "FROM qnm.marine_vessel WHERE expiry_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_vessel_open: %d rows', len(frame))
    return frame


def load_marine_vessel_delta(conn, container_count: int) -> pd.DataFrame:
    """Read the marine vessel rows for one container count and tidy the column types."""
    query = (
        "SELECT vessel_no, marine_ref, remarks, voyage_ref, container_count, gross_weight_kg "
        "FROM qnm.marine_vessel WHERE container_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_vessel_delta: %d rows', len(frame))
    return frame


def load_marine_vessel_open_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the marine vessel rows for one currency code and tidy the column types."""
    query = (
        "SELECT vessel_no, marine_ref, remarks, voyage_ref, container_count, gross_weight_kg "
        "FROM qnm.marine_vessel WHERE currency_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_vessel_open_2: %d rows', len(frame))
    return frame


def is_marine_vessel_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine vessel re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_vessel_period_2(conn, created_by: str) -> pd.DataFrame:
    """Read the marine vessel rows for one created by and tidy the column types."""
    query = (
        "SELECT vessel_no, marine_ref, remarks, voyage_ref, container_count, gross_weight_kg "
        "FROM qnm.marine_vessel WHERE created_by = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_vessel_period_2: %d rows', len(frame))
    return frame


def is_marine_vessel_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine vessel recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_vessel_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine vessel extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_vessel_delta_2(conn, remarks: str) -> pd.DataFrame:
    """Read the marine vessel rows for one remarks and tidy the column types."""
    query = (
        "SELECT vessel_no, marine_ref, remarks, voyage_ref, container_count, gross_weight_kg "
        "FROM qnm.marine_vessel WHERE remarks = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_vessel_delta_2: %d rows', len(frame))
    return frame


def is_marine_vessel_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine vessel reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_vessel_open_3(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the marine vessel rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT vessel_no, marine_ref, remarks, voyage_ref, container_count, gross_weight_kg "
        "FROM qnm.marine_vessel WHERE gross_weight_kg = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_vessel_open_3: %d rows', len(frame))
    return frame


def load_marine_vessel_period_3(conn, vessel_name: str) -> pd.DataFrame:
    """Read the marine vessel rows for one vessel name and tidy the column types."""
    query = (
        "SELECT vessel_no, marine_ref, remarks, voyage_ref, container_count, gross_weight_kg "
        "FROM qnm.marine_vessel WHERE vessel_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_vessel_period_3: %d rows', len(frame))
    return frame



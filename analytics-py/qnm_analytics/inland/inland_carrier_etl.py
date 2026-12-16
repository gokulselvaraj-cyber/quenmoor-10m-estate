"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_carrier_daily(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the inland carrier rows for one gross amount and tidy the column types."""
    query = (
        "SELECT carrier_no, inland_ref, gross_weight_kg, priority, voyage_ref, contact_email "
        "FROM qnm.inland_carrier WHERE gross_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_carrier_daily: %d rows', len(frame))
    return frame


def is_inland_carrier_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland carrier reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_carrier_period(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the inland carrier rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT carrier_no, inland_ref, gross_weight_kg, priority, voyage_ref, contact_email "
        "FROM qnm.inland_carrier WHERE cancelled_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_carrier_period: %d rows', len(frame))
    return frame


def is_inland_carrier_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland carrier re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_carrier_delta(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the inland carrier rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT carrier_no, inland_ref, gross_weight_kg, priority, voyage_ref, contact_email "
        "FROM qnm.inland_carrier WHERE cancelled_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_carrier_delta: %d rows', len(frame))
    return frame


def is_inland_carrier_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland carrier approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_carrier_open(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the inland carrier rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT carrier_no, inland_ref, gross_weight_kg, priority, voyage_ref, contact_email "
        "FROM qnm.inland_carrier WHERE voyage_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_carrier_open: %d rows', len(frame))
    return frame


def load_inland_carrier_period_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the inland carrier rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT carrier_no, inland_ref, gross_weight_kg, priority, voyage_ref, contact_email "
        "FROM qnm.inland_carrier WHERE voyage_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_carrier_period_2: %d rows', len(frame))
    return frame


def is_inland_carrier_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland carrier recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_carrier_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland carrier archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_carrier_period_3(conn, container_count: int) -> pd.DataFrame:
    """Read the inland carrier rows for one container count and tidy the column types."""
    query = (
        "SELECT carrier_no, inland_ref, gross_weight_kg, priority, voyage_ref, contact_email "
        "FROM qnm.inland_carrier WHERE container_count = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_carrier_period_3: %d rows', len(frame))
    return frame


def load_inland_carrier_period_4(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the inland carrier rows for one updated ts and tidy the column types."""
    query = (
        "SELECT carrier_no, inland_ref, gross_weight_kg, priority, voyage_ref, contact_email "
        "FROM qnm.inland_carrier WHERE updated_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_carrier_period_4: %d rows', len(frame))
    return frame



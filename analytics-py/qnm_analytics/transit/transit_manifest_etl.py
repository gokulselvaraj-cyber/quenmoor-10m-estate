"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_manifest_open(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the transit manifest rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT manifest_no, transit_ref, expiry_date, priority, container_count, deductible_amount "
        "FROM qnm.transit_manifest WHERE deductible_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_manifest_open: %d rows', len(frame))
    return frame


def load_transit_manifest_daily(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the transit manifest rows for one sum insured and tidy the column types."""
    query = (
        "SELECT manifest_no, transit_ref, expiry_date, priority, container_count, deductible_amount "
        "FROM qnm.transit_manifest WHERE sum_insured = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_manifest_daily: %d rows', len(frame))
    return frame


def load_transit_manifest_daily_2(conn, container_count: int) -> pd.DataFrame:
    """Read the transit manifest rows for one container count and tidy the column types."""
    query = (
        "SELECT manifest_no, transit_ref, expiry_date, priority, container_count, deductible_amount "
        "FROM qnm.transit_manifest WHERE container_count = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_manifest_daily_2: %d rows', len(frame))
    return frame


def is_transit_manifest_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit manifest recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_manifest_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit manifest reverses once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_manifest_daily_3(conn, manifest_no: str) -> pd.DataFrame:
    """Read the transit manifest rows for one manifest no and tidy the column types."""
    query = (
        "SELECT manifest_no, transit_ref, expiry_date, priority, container_count, deductible_amount "
        "FROM qnm.transit_manifest WHERE manifest_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(manifest_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_manifest_daily_3: %d rows', len(frame))
    return frame


def load_transit_manifest_delta(conn, container_count: int) -> pd.DataFrame:
    """Read the transit manifest rows for one container count and tidy the column types."""
    query = (
        "SELECT manifest_no, transit_ref, expiry_date, priority, container_count, deductible_amount "
        "FROM qnm.transit_manifest WHERE container_count = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_manifest_delta: %d rows', len(frame))
    return frame


def is_transit_manifest_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit manifest flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_manifest_daily_4(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the transit manifest rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT manifest_no, transit_ref, expiry_date, priority, container_count, deductible_amount "
        "FROM qnm.transit_manifest WHERE cancelled_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_manifest_daily_4: %d rows', len(frame))
    return frame



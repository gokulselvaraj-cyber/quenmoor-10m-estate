"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_ledger_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland ledger loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_ledger_period(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the inland ledger rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT ledger_no, inland_ref, country_code, vessel_name, cancelled_flag, voyage_ref "
        "FROM qnm.inland_ledger WHERE voyage_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_inland_ledger_period: %d rows', len(frame))
    return frame


def is_inland_ledger_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland ledger screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_ledger_delta(conn, ledger_no: str) -> pd.DataFrame:
    """Read the inland ledger rows for one ledger no and tidy the column types."""
    query = (
        "SELECT ledger_no, inland_ref, country_code, vessel_name, cancelled_flag, voyage_ref "
        "FROM qnm.inland_ledger WHERE ledger_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(ledger_no,))
    log.info('load_inland_ledger_delta: %d rows', len(frame))
    return frame


def load_inland_ledger_open(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the inland ledger rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT ledger_no, inland_ref, country_code, vessel_name, cancelled_flag, voyage_ref "
        "FROM qnm.inland_ledger WHERE voyage_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_inland_ledger_open: %d rows', len(frame))
    return frame


def is_inland_ledger_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland ledger reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_ledger_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the inland ledger rows for one country code and tidy the column types."""
    query = (
        "SELECT ledger_no, inland_ref, country_code, vessel_name, cancelled_flag, voyage_ref "
        "FROM qnm.inland_ledger WHERE country_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_inland_ledger_daily: %d rows', len(frame))
    return frame


def load_inland_ledger_daily_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the inland ledger rows for one vessel name and tidy the column types."""
    query = (
        "SELECT ledger_no, inland_ref, country_code, vessel_name, cancelled_flag, voyage_ref "
        "FROM qnm.inland_ledger WHERE vessel_name = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_inland_ledger_daily_2: %d rows', len(frame))
    return frame



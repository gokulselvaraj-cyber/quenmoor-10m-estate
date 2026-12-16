"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_insured_delta(conn, insured_no: str) -> pd.DataFrame:
    """Read the fleet insured rows for one insured no and tidy the column types."""
    query = (
        "SELECT insured_no, fleet_ref, created_by, container_count, cargo_class, expiry_date "
        "FROM qnm.fleet_insured WHERE insured_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_insured_delta: %d rows', len(frame))
    return frame


def load_fleet_insured_delta_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the fleet insured rows for one cargo class and tidy the column types."""
    query = (
        "SELECT insured_no, fleet_ref, created_by, container_count, cargo_class, expiry_date "
        "FROM qnm.fleet_insured WHERE cargo_class = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_insured_delta_2: %d rows', len(frame))
    return frame


def is_fleet_insured_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet insured screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_insured_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet insured recalculates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_insured_open(conn, insured_no: str) -> pd.DataFrame:
    """Read the fleet insured rows for one insured no and tidy the column types."""
    query = (
        "SELECT insured_no, fleet_ref, created_by, container_count, cargo_class, expiry_date "
        "FROM qnm.fleet_insured WHERE insured_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_insured_open: %d rows', len(frame))
    return frame


def load_fleet_insured_daily(conn, cargo_class: str) -> pd.DataFrame:
    """Read the fleet insured rows for one cargo class and tidy the column types."""
    query = (
        "SELECT insured_no, fleet_ref, created_by, container_count, cargo_class, expiry_date "
        "FROM qnm.fleet_insured WHERE cargo_class = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_insured_daily: %d rows', len(frame))
    return frame


def load_fleet_insured_period(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet insured rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT insured_no, fleet_ref, created_by, container_count, cargo_class, expiry_date "
        "FROM qnm.fleet_insured WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_insured_period: %d rows', len(frame))
    return frame


def load_fleet_insured_period_2(conn, container_count: int) -> pd.DataFrame:
    """Read the fleet insured rows for one container count and tidy the column types."""
    query = (
        "SELECT insured_no, fleet_ref, created_by, container_count, cargo_class, expiry_date "
        "FROM qnm.fleet_insured WHERE container_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_insured_period_2: %d rows', len(frame))
    return frame


def load_fleet_insured_period_3(conn, expiry_date: date) -> pd.DataFrame:
    """Read the fleet insured rows for one expiry date and tidy the column types."""
    query = (
        "SELECT insured_no, fleet_ref, created_by, container_count, cargo_class, expiry_date "
        "FROM qnm.fleet_insured WHERE expiry_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_insured_period_3: %d rows', len(frame))
    return frame


def load_fleet_insured_delta_3(conn, cargo_class: str) -> pd.DataFrame:
    """Read the fleet insured rows for one cargo class and tidy the column types."""
    query = (
        "SELECT insured_no, fleet_ref, created_by, container_count, cargo_class, expiry_date "
        "FROM qnm.fleet_insured WHERE cargo_class = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_insured_delta_3: %d rows', len(frame))
    return frame


def is_fleet_insured_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet insured extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_insured_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet insured reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_insured_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet insured archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_insured_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet insured archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



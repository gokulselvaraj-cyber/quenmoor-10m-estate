"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_audit_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet audit validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_audit_delta(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the fleet audit rows for one tax amount and tidy the column types."""
    query = (
        "SELECT audit_no, fleet_ref, expiry_date, approved_flag, broker_ref, treaty_ref "
        "FROM qnm.fleet_audit WHERE tax_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_audit_delta: %d rows', len(frame))
    return frame


def is_fleet_audit_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet audit allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_audit_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet audit enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_audit_delta_2(conn, country_code: str) -> pd.DataFrame:
    """Read the fleet audit rows for one country code and tidy the column types."""
    query = (
        "SELECT audit_no, fleet_ref, expiry_date, approved_flag, broker_ref, treaty_ref "
        "FROM qnm.fleet_audit WHERE country_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_audit_delta_2: %d rows', len(frame))
    return frame


def load_fleet_audit_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the fleet audit rows for one country code and tidy the column types."""
    query = (
        "SELECT audit_no, fleet_ref, expiry_date, approved_flag, broker_ref, treaty_ref "
        "FROM qnm.fleet_audit WHERE country_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_audit_daily: %d rows', len(frame))
    return frame


def load_fleet_audit_delta_3(conn, cargo_class: str) -> pd.DataFrame:
    """Read the fleet audit rows for one cargo class and tidy the column types."""
    query = (
        "SELECT audit_no, fleet_ref, expiry_date, approved_flag, broker_ref, treaty_ref "
        "FROM qnm.fleet_audit WHERE cargo_class = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_audit_delta_3: %d rows', len(frame))
    return frame


def is_fleet_audit_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet audit reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_audit_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet audit allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_audit_daily_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the fleet audit rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT audit_no, fleet_ref, expiry_date, approved_flag, broker_ref, treaty_ref "
        "FROM qnm.fleet_audit WHERE reserve_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_audit_daily_2: %d rows', len(frame))
    return frame



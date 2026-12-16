"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_payment_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet payment flags ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_payment_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the fleet payment rows for one cargo class and tidy the column types."""
    query = (
        "SELECT payment_no, fleet_ref, lien_flag, line_count, peril_code, treaty_ref "
        "FROM qnm.fleet_payment WHERE cargo_class = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_fleet_payment_delta: %d rows', len(frame))
    return frame


def load_fleet_payment_daily(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the fleet payment rows for one lien flag and tidy the column types."""
    query = (
        "SELECT payment_no, fleet_ref, lien_flag, line_count, peril_code, treaty_ref "
        "FROM qnm.fleet_payment WHERE lien_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_fleet_payment_daily: %d rows', len(frame))
    return frame


def load_fleet_payment_delta_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the fleet payment rows for one effective date and tidy the column types."""
    query = (
        "SELECT payment_no, fleet_ref, lien_flag, line_count, peril_code, treaty_ref "
        "FROM qnm.fleet_payment WHERE effective_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    log.info('load_fleet_payment_delta_2: %d rows', len(frame))
    return frame


def is_fleet_payment_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet payment posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_payment_daily_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the fleet payment rows for one approved flag and tidy the column types."""
    query = (
        "SELECT payment_no, fleet_ref, lien_flag, line_count, peril_code, treaty_ref "
        "FROM qnm.fleet_payment WHERE approved_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    log.info('load_fleet_payment_daily_2: %d rows', len(frame))
    return frame


def is_fleet_payment_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet payment reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_payment_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet payment re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_payment_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet payment allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_payment_delta_3(conn, peril_code: str) -> pd.DataFrame:
    """Read the fleet payment rows for one peril code and tidy the column types."""
    query = (
        "SELECT payment_no, fleet_ref, lien_flag, line_count, peril_code, treaty_ref "
        "FROM qnm.fleet_payment WHERE peril_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    log.info('load_fleet_payment_delta_3: %d rows', len(frame))
    return frame


def load_fleet_payment_period(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the fleet payment rows for one approved flag and tidy the column types."""
    query = (
        "SELECT payment_no, fleet_ref, lien_flag, line_count, peril_code, treaty_ref "
        "FROM qnm.fleet_payment WHERE approved_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    log.info('load_fleet_payment_period: %d rows', len(frame))
    return frame


def load_fleet_payment_delta_4(conn, line_count: int) -> pd.DataFrame:
    """Read the fleet payment rows for one line count and tidy the column types."""
    query = (
        "SELECT payment_no, fleet_ref, lien_flag, line_count, peril_code, treaty_ref "
        "FROM qnm.fleet_payment WHERE line_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_fleet_payment_delta_4: %d rows', len(frame))
    return frame



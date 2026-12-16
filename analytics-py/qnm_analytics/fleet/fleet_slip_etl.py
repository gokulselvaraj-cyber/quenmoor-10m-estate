"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_slip_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the fleet slip rows for one cargo class and tidy the column types."""
    query = (
        "SELECT slip_no, fleet_ref, voyage_ref, rate_pct, line_count, container_count "
        "FROM qnm.fleet_slip WHERE cargo_class = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_fleet_slip_delta: %d rows', len(frame))
    return frame


def load_fleet_slip_period(conn, contact_email: str) -> pd.DataFrame:
    """Read the fleet slip rows for one contact email and tidy the column types."""
    query = (
        "SELECT slip_no, fleet_ref, voyage_ref, rate_pct, line_count, container_count "
        "FROM qnm.fleet_slip WHERE contact_email = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_fleet_slip_period: %d rows', len(frame))
    return frame


def is_fleet_slip_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet slip reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_slip_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet slip flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_slip_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet slip reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_slip_delta_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the fleet slip rows for one contact email and tidy the column types."""
    query = (
        "SELECT slip_no, fleet_ref, voyage_ref, rate_pct, line_count, container_count "
        "FROM qnm.fleet_slip WHERE contact_email = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_fleet_slip_delta_2: %d rows', len(frame))
    return frame


def load_fleet_slip_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the fleet slip rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT slip_no, fleet_ref, voyage_ref, rate_pct, line_count, container_count "
        "FROM qnm.fleet_slip WHERE voyage_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_fleet_slip_daily: %d rows', len(frame))
    return frame



"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_voyage_daily(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the fleet voyage rows for one gross amount and tidy the column types."""
    query = (
        "SELECT voyage_no, fleet_ref, peril_code, gross_amount, treaty_ref, updated_ts "
        "FROM qnm.fleet_voyage WHERE gross_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_voyage_daily: %d rows', len(frame))
    return frame


def is_fleet_voyage_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet voyage extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_voyage_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet voyage reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_voyage_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet voyage archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_voyage_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet voyage reverses for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_voyage_delta(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the fleet voyage rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT voyage_no, fleet_ref, peril_code, gross_amount, treaty_ref, updated_ts "
        "FROM qnm.fleet_voyage WHERE treaty_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_voyage_delta: %d rows', len(frame))
    return frame


def load_fleet_voyage_open(conn, peril_code: str) -> pd.DataFrame:
    """Read the fleet voyage rows for one peril code and tidy the column types."""
    query = (
        "SELECT voyage_no, fleet_ref, peril_code, gross_amount, treaty_ref, updated_ts "
        "FROM qnm.fleet_voyage WHERE peril_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_voyage_open: %d rows', len(frame))
    return frame



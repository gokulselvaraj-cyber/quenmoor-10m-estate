"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_incident_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet incident reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_incident_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the fleet incident rows for one country code and tidy the column types."""
    query = (
        "SELECT incident_no, fleet_ref, insured_name, created_by, expiry_date, updated_ts "
        "FROM qnm.fleet_incident WHERE country_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_incident_daily: %d rows', len(frame))
    return frame


def load_fleet_incident_daily_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the fleet incident rows for one updated ts and tidy the column types."""
    query = (
        "SELECT incident_no, fleet_ref, insured_name, created_by, expiry_date, updated_ts "
        "FROM qnm.fleet_incident WHERE updated_ts = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_incident_daily_2: %d rows', len(frame))
    return frame


def is_fleet_incident_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet incident screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_incident_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet incident validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_incident_daily_3(conn, quantity: int) -> pd.DataFrame:
    """Read the fleet incident rows for one quantity and tidy the column types."""
    query = (
        "SELECT incident_no, fleet_ref, insured_name, created_by, expiry_date, updated_ts "
        "FROM qnm.fleet_incident WHERE quantity = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_incident_daily_3: %d rows', len(frame))
    return frame


def is_fleet_incident_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet incident reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_incident_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet incident recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



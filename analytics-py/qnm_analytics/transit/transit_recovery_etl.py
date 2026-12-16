"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_recovery_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the transit recovery rows for one gross amount and tidy the column types."""
    query = (
        "SELECT recovery_no, transit_ref, insured_name, broker_ref, created_by, country_code "
        "FROM qnm.transit_recovery WHERE gross_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    log.info('load_transit_recovery_delta: %d rows', len(frame))
    return frame


def load_transit_recovery_delta_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the transit recovery rows for one contact email and tidy the column types."""
    query = (
        "SELECT recovery_no, transit_ref, insured_name, broker_ref, created_by, country_code "
        "FROM qnm.transit_recovery WHERE contact_email = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_transit_recovery_delta_2: %d rows', len(frame))
    return frame


def is_transit_recovery_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit recovery loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_recovery_delta_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the transit recovery rows for one insured name and tidy the column types."""
    query = (
        "SELECT recovery_no, transit_ref, insured_name, broker_ref, created_by, country_code "
        "FROM qnm.transit_recovery WHERE insured_name = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_transit_recovery_delta_3: %d rows', len(frame))
    return frame


def load_transit_recovery_period(conn, insured_name: str) -> pd.DataFrame:
    """Read the transit recovery rows for one insured name and tidy the column types."""
    query = (
        "SELECT recovery_no, transit_ref, insured_name, broker_ref, created_by, country_code "
        "FROM qnm.transit_recovery WHERE insured_name = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_transit_recovery_period: %d rows', len(frame))
    return frame


def load_transit_recovery_daily(conn, insured_name: str) -> pd.DataFrame:
    """Read the transit recovery rows for one insured name and tidy the column types."""
    query = (
        "SELECT recovery_no, transit_ref, insured_name, broker_ref, created_by, country_code "
        "FROM qnm.transit_recovery WHERE insured_name = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_transit_recovery_daily: %d rows', len(frame))
    return frame



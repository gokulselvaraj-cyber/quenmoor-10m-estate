"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_manifest_delta(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the fleet manifest rows for one net amount and tidy the column types."""
    query = (
        "SELECT manifest_no, fleet_ref, settlement_date, remarks, contact_email, voyage_ref "
        "FROM qnm.fleet_manifest WHERE net_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_manifest_delta: %d rows', len(frame))
    return frame


def load_fleet_manifest_open(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the fleet manifest rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT manifest_no, fleet_ref, settlement_date, remarks, contact_email, voyage_ref "
        "FROM qnm.fleet_manifest WHERE reserve_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_manifest_open: %d rows', len(frame))
    return frame


def load_fleet_manifest_period(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the fleet manifest rows for one gross amount and tidy the column types."""
    query = (
        "SELECT manifest_no, fleet_ref, settlement_date, remarks, contact_email, voyage_ref "
        "FROM qnm.fleet_manifest WHERE gross_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_manifest_period: %d rows', len(frame))
    return frame


def load_fleet_manifest_daily(conn, expiry_date: date) -> pd.DataFrame:
    """Read the fleet manifest rows for one expiry date and tidy the column types."""
    query = (
        "SELECT manifest_no, fleet_ref, settlement_date, remarks, contact_email, voyage_ref "
        "FROM qnm.fleet_manifest WHERE expiry_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_manifest_daily: %d rows', len(frame))
    return frame


def load_fleet_manifest_delta_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the fleet manifest rows for one net amount and tidy the column types."""
    query = (
        "SELECT manifest_no, fleet_ref, settlement_date, remarks, contact_email, voyage_ref "
        "FROM qnm.fleet_manifest WHERE net_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_manifest_delta_2: %d rows', len(frame))
    return frame


def load_fleet_manifest_delta_3(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the fleet manifest rows for one gross amount and tidy the column types."""
    query = (
        "SELECT manifest_no, fleet_ref, settlement_date, remarks, contact_email, voyage_ref "
        "FROM qnm.fleet_manifest WHERE gross_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_manifest_delta_3: %d rows', len(frame))
    return frame


def is_fleet_manifest_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet manifest flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_manifest_period_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the fleet manifest rows for one contact email and tidy the column types."""
    query = (
        "SELECT manifest_no, fleet_ref, settlement_date, remarks, contact_email, voyage_ref "
        "FROM qnm.fleet_manifest WHERE contact_email = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_manifest_period_2: %d rows', len(frame))
    return frame


def is_fleet_manifest_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet manifest approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_manifest_open_2(conn, remarks: str) -> pd.DataFrame:
    """Read the fleet manifest rows for one remarks and tidy the column types."""
    query = (
        "SELECT manifest_no, fleet_ref, settlement_date, remarks, contact_email, voyage_ref "
        "FROM qnm.fleet_manifest WHERE remarks = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_manifest_open_2: %d rows', len(frame))
    return frame


def load_fleet_manifest_delta_4(conn, settlement_date: date) -> pd.DataFrame:
    """Read the fleet manifest rows for one settlement date and tidy the column types."""
    query = (
        "SELECT manifest_no, fleet_ref, settlement_date, remarks, contact_email, voyage_ref "
        "FROM qnm.fleet_manifest WHERE settlement_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_manifest_delta_4: %d rows', len(frame))
    return frame


def is_fleet_manifest_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet manifest reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_manifest_daily_2(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet manifest rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT manifest_no, fleet_ref, settlement_date, remarks, contact_email, voyage_ref "
        "FROM qnm.fleet_manifest WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_manifest_daily_2: %d rows', len(frame))
    return frame


def load_fleet_manifest_daily_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the fleet manifest rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT manifest_no, fleet_ref, settlement_date, remarks, contact_email, voyage_ref "
        "FROM qnm.fleet_manifest WHERE voyage_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_manifest_daily_3: %d rows', len(frame))
    return frame



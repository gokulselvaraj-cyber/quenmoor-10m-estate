"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_bordereau_open(conn, contact_email: str) -> pd.DataFrame:
    """Read the fleet bordereau rows for one contact email and tidy the column types."""
    query = (
        "SELECT bordereau_no, fleet_ref, peril_code, contact_email, priority, gross_weight_kg "
        "FROM qnm.fleet_bordereau WHERE contact_email = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_bordereau_open: %d rows', len(frame))
    return frame


def load_fleet_bordereau_open_2(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet bordereau rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT bordereau_no, fleet_ref, peril_code, contact_email, priority, gross_weight_kg "
        "FROM qnm.fleet_bordereau WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_bordereau_open_2: %d rows', len(frame))
    return frame


def is_fleet_bordereau_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet bordereau archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_bordereau_open_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the fleet bordereau rows for one contact email and tidy the column types."""
    query = (
        "SELECT bordereau_no, fleet_ref, peril_code, contact_email, priority, gross_weight_kg "
        "FROM qnm.fleet_bordereau WHERE contact_email = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_bordereau_open_3: %d rows', len(frame))
    return frame


def load_fleet_bordereau_period(conn, container_count: int) -> pd.DataFrame:
    """Read the fleet bordereau rows for one container count and tidy the column types."""
    query = (
        "SELECT bordereau_no, fleet_ref, peril_code, contact_email, priority, gross_weight_kg "
        "FROM qnm.fleet_bordereau WHERE container_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_bordereau_period: %d rows', len(frame))
    return frame


def is_fleet_bordereau_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet bordereau reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_bordereau_daily(conn, contact_email: str) -> pd.DataFrame:
    """Read the fleet bordereau rows for one contact email and tidy the column types."""
    query = (
        "SELECT bordereau_no, fleet_ref, peril_code, contact_email, priority, gross_weight_kg "
        "FROM qnm.fleet_bordereau WHERE contact_email = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_bordereau_daily: %d rows', len(frame))
    return frame


def load_fleet_bordereau_daily_2(conn, quantity: int) -> pd.DataFrame:
    """Read the fleet bordereau rows for one quantity and tidy the column types."""
    query = (
        "SELECT bordereau_no, fleet_ref, peril_code, contact_email, priority, gross_weight_kg "
        "FROM qnm.fleet_bordereau WHERE quantity = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_bordereau_daily_2: %d rows', len(frame))
    return frame


def is_fleet_bordereau_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet bordereau approves for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_bordereau_delta(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the fleet bordereau rows for one updated ts and tidy the column types."""
    query = (
        "SELECT bordereau_no, fleet_ref, peril_code, contact_email, priority, gross_weight_kg "
        "FROM qnm.fleet_bordereau WHERE updated_ts = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_bordereau_delta: %d rows', len(frame))
    return frame


def load_fleet_bordereau_open_4(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the fleet bordereau rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT bordereau_no, fleet_ref, peril_code, contact_email, priority, gross_weight_kg "
        "FROM qnm.fleet_bordereau WHERE voyage_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_bordereau_open_4: %d rows', len(frame))
    return frame


def load_fleet_bordereau_period_2(conn, status_code: str) -> pd.DataFrame:
    """Read the fleet bordereau rows for one status code and tidy the column types."""
    query = (
        "SELECT bordereau_no, fleet_ref, peril_code, contact_email, priority, gross_weight_kg "
        "FROM qnm.fleet_bordereau WHERE status_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_bordereau_period_2: %d rows', len(frame))
    return frame


def load_fleet_bordereau_delta_2(conn, status_code: str) -> pd.DataFrame:
    """Read the fleet bordereau rows for one status code and tidy the column types."""
    query = (
        "SELECT bordereau_no, fleet_ref, peril_code, contact_email, priority, gross_weight_kg "
        "FROM qnm.fleet_bordereau WHERE status_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_bordereau_delta_2: %d rows', len(frame))
    return frame



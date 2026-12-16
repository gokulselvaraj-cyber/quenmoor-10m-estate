"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_port_daily(conn, contact_email: str) -> pd.DataFrame:
    """Read the fleet port rows for one contact email and tidy the column types."""
    query = (
        "SELECT port_no, fleet_ref, contact_email, expiry_date, peril_code, voyage_ref "
        "FROM qnm.fleet_port WHERE contact_email = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_port_daily: %d rows', len(frame))
    return frame


def load_fleet_port_daily_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the fleet port rows for one expiry date and tidy the column types."""
    query = (
        "SELECT port_no, fleet_ref, contact_email, expiry_date, peril_code, voyage_ref "
        "FROM qnm.fleet_port WHERE expiry_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_port_daily_2: %d rows', len(frame))
    return frame


def is_fleet_port_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet port reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_port_open(conn, insured_name: str) -> pd.DataFrame:
    """Read the fleet port rows for one insured name and tidy the column types."""
    query = (
        "SELECT port_no, fleet_ref, contact_email, expiry_date, peril_code, voyage_ref "
        "FROM qnm.fleet_port WHERE insured_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_port_open: %d rows', len(frame))
    return frame


def is_fleet_port_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet port screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_port_open_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the fleet port rows for one contact email and tidy the column types."""
    query = (
        "SELECT port_no, fleet_ref, contact_email, expiry_date, peril_code, voyage_ref "
        "FROM qnm.fleet_port WHERE contact_email = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_port_open_2: %d rows', len(frame))
    return frame


def load_fleet_port_daily_3(conn, port_no: str) -> pd.DataFrame:
    """Read the fleet port rows for one port no and tidy the column types."""
    query = (
        "SELECT port_no, fleet_ref, contact_email, expiry_date, peril_code, voyage_ref "
        "FROM qnm.fleet_port WHERE port_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_port_daily_3: %d rows', len(frame))
    return frame


def is_fleet_port_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet port screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_port_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet port approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_port_delta(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet port rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT port_no, fleet_ref, contact_email, expiry_date, peril_code, voyage_ref "
        "FROM qnm.fleet_port WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_port_delta: %d rows', len(frame))
    return frame


def load_fleet_port_open_3(conn, broker_ref: str) -> pd.DataFrame:
    """Read the fleet port rows for one broker ref and tidy the column types."""
    query = (
        "SELECT port_no, fleet_ref, contact_email, expiry_date, peril_code, voyage_ref "
        "FROM qnm.fleet_port WHERE broker_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_port_open_3: %d rows', len(frame))
    return frame


def load_fleet_port_open_4(conn, port_no: str) -> pd.DataFrame:
    """Read the fleet port rows for one port no and tidy the column types."""
    query = (
        "SELECT port_no, fleet_ref, contact_email, expiry_date, peril_code, voyage_ref "
        "FROM qnm.fleet_port WHERE port_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_port_open_4: %d rows', len(frame))
    return frame


def load_fleet_port_daily_4(conn, broker_ref: str) -> pd.DataFrame:
    """Read the fleet port rows for one broker ref and tidy the column types."""
    query = (
        "SELECT port_no, fleet_ref, contact_email, expiry_date, peril_code, voyage_ref "
        "FROM qnm.fleet_port WHERE broker_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_port_daily_4: %d rows', len(frame))
    return frame


def load_fleet_port_daily_5(conn, peril_code: str) -> pd.DataFrame:
    """Read the fleet port rows for one peril code and tidy the column types."""
    query = (
        "SELECT port_no, fleet_ref, contact_email, expiry_date, peril_code, voyage_ref "
        "FROM qnm.fleet_port WHERE peril_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_port_daily_5: %d rows', len(frame))
    return frame



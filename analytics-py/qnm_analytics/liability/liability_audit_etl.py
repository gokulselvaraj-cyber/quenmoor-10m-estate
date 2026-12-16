"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_audit_period(conn, settlement_date: date) -> pd.DataFrame:
    """Read the liability audit rows for one settlement date and tidy the column types."""
    query = (
        "SELECT audit_no, liability_ref, cargo_class, treaty_ref, expiry_date, country_code "
        "FROM qnm.liability_audit WHERE settlement_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_liability_audit_period: %d rows', len(frame))
    return frame


def load_liability_audit_open(conn, cargo_class: str) -> pd.DataFrame:
    """Read the liability audit rows for one cargo class and tidy the column types."""
    query = (
        "SELECT audit_no, liability_ref, cargo_class, treaty_ref, expiry_date, country_code "
        "FROM qnm.liability_audit WHERE cargo_class = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_liability_audit_open: %d rows', len(frame))
    return frame


def load_liability_audit_daily(conn, expiry_date: date) -> pd.DataFrame:
    """Read the liability audit rows for one expiry date and tidy the column types."""
    query = (
        "SELECT audit_no, liability_ref, cargo_class, treaty_ref, expiry_date, country_code "
        "FROM qnm.liability_audit WHERE expiry_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_liability_audit_daily: %d rows', len(frame))
    return frame


def load_liability_audit_period_2(conn, audit_no: str) -> pd.DataFrame:
    """Read the liability audit rows for one audit no and tidy the column types."""
    query = (
        "SELECT audit_no, liability_ref, cargo_class, treaty_ref, expiry_date, country_code "
        "FROM qnm.liability_audit WHERE audit_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(audit_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_liability_audit_period_2: %d rows', len(frame))
    return frame


def is_liability_audit_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability audit loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_audit_open_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the liability audit rows for one contact email and tidy the column types."""
    query = (
        "SELECT audit_no, liability_ref, cargo_class, treaty_ref, expiry_date, country_code "
        "FROM qnm.liability_audit WHERE contact_email = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_liability_audit_open_2: %d rows', len(frame))
    return frame


def load_liability_audit_delta(conn, expiry_date: date) -> pd.DataFrame:
    """Read the liability audit rows for one expiry date and tidy the column types."""
    query = (
        "SELECT audit_no, liability_ref, cargo_class, treaty_ref, expiry_date, country_code "
        "FROM qnm.liability_audit WHERE expiry_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_liability_audit_delta: %d rows', len(frame))
    return frame


def load_liability_audit_daily_2(conn, audit_no: str) -> pd.DataFrame:
    """Read the liability audit rows for one audit no and tidy the column types."""
    query = (
        "SELECT audit_no, liability_ref, cargo_class, treaty_ref, expiry_date, country_code "
        "FROM qnm.liability_audit WHERE audit_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(audit_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_liability_audit_daily_2: %d rows', len(frame))
    return frame



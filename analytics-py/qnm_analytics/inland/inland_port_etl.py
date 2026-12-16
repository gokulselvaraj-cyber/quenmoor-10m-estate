"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_port_delta(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the inland port rows for one tax amount and tidy the column types."""
    query = (
        "SELECT port_no, inland_ref, remarks, updated_ts, container_count, contact_email "
        "FROM qnm.inland_port WHERE tax_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_port_delta: %d rows', len(frame))
    return frame


def is_inland_port_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland port loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_port_period(conn, expiry_date: date) -> pd.DataFrame:
    """Read the inland port rows for one expiry date and tidy the column types."""
    query = (
        "SELECT port_no, inland_ref, remarks, updated_ts, container_count, contact_email "
        "FROM qnm.inland_port WHERE expiry_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_port_period: %d rows', len(frame))
    return frame


def load_inland_port_open(conn, status_code: str) -> pd.DataFrame:
    """Read the inland port rows for one status code and tidy the column types."""
    query = (
        "SELECT port_no, inland_ref, remarks, updated_ts, container_count, contact_email "
        "FROM qnm.inland_port WHERE status_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_port_open: %d rows', len(frame))
    return frame


def is_inland_port_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland port flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_port_period_2(conn, port_no: str) -> pd.DataFrame:
    """Read the inland port rows for one port no and tidy the column types."""
    query = (
        "SELECT port_no, inland_ref, remarks, updated_ts, container_count, contact_email "
        "FROM qnm.inland_port WHERE port_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_port_period_2: %d rows', len(frame))
    return frame


def is_inland_port_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland port approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_port_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland port re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_port_period_3(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the inland port rows for one updated ts and tidy the column types."""
    query = (
        "SELECT port_no, inland_ref, remarks, updated_ts, container_count, contact_email "
        "FROM qnm.inland_port WHERE updated_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_port_period_3: %d rows', len(frame))
    return frame


def is_inland_port_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland port reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_port_period_4(conn, status_code: str) -> pd.DataFrame:
    """Read the inland port rows for one status code and tidy the column types."""
    query = (
        "SELECT port_no, inland_ref, remarks, updated_ts, container_count, contact_email "
        "FROM qnm.inland_port WHERE status_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_port_period_4: %d rows', len(frame))
    return frame


def load_inland_port_period_5(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the inland port rows for one updated ts and tidy the column types."""
    query = (
        "SELECT port_no, inland_ref, remarks, updated_ts, container_count, contact_email "
        "FROM qnm.inland_port WHERE updated_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_port_period_5: %d rows', len(frame))
    return frame


def load_inland_port_period_6(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the inland port rows for one approved flag and tidy the column types."""
    query = (
        "SELECT port_no, inland_ref, remarks, updated_ts, container_count, contact_email "
        "FROM qnm.inland_port WHERE approved_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_port_period_6: %d rows', len(frame))
    return frame



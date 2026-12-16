"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_incident_delta(conn, status_code: str) -> pd.DataFrame:
    """Read the broker incident rows for one status code and tidy the column types."""
    query = (
        "SELECT incident_no, broker_ref, created_ts, expiry_date, effective_date, currency_code "
        "FROM qnm.broker_incident WHERE status_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_incident_delta: %d rows', len(frame))
    return frame


def is_broker_incident_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker incident approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_incident_open(conn, status_code: str) -> pd.DataFrame:
    """Read the broker incident rows for one status code and tidy the column types."""
    query = (
        "SELECT incident_no, broker_ref, created_ts, expiry_date, effective_date, currency_code "
        "FROM qnm.broker_incident WHERE status_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_incident_open: %d rows', len(frame))
    return frame


def is_broker_incident_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker incident approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_incident_period(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the broker incident rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT incident_no, broker_ref, created_ts, expiry_date, effective_date, currency_code "
        "FROM qnm.broker_incident WHERE deductible_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_incident_period: %d rows', len(frame))
    return frame


def load_broker_incident_delta_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the broker incident rows for one created ts and tidy the column types."""
    query = (
        "SELECT incident_no, broker_ref, created_ts, expiry_date, effective_date, currency_code "
        "FROM qnm.broker_incident WHERE created_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_incident_delta_2: %d rows', len(frame))
    return frame


def is_broker_incident_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker incident approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_incident_open_2(conn, incident_no: str) -> pd.DataFrame:
    """Read the broker incident rows for one incident no and tidy the column types."""
    query = (
        "SELECT incident_no, broker_ref, created_ts, expiry_date, effective_date, currency_code "
        "FROM qnm.broker_incident WHERE incident_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(incident_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_incident_open_2: %d rows', len(frame))
    return frame


def load_broker_incident_period_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker incident rows for one broker ref and tidy the column types."""
    query = (
        "SELECT incident_no, broker_ref, created_ts, expiry_date, effective_date, currency_code "
        "FROM qnm.broker_incident WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_incident_period_2: %d rows', len(frame))
    return frame


def load_broker_incident_period_3(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker incident rows for one broker ref and tidy the column types."""
    query = (
        "SELECT incident_no, broker_ref, created_ts, expiry_date, effective_date, currency_code "
        "FROM qnm.broker_incident WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_incident_period_3: %d rows', len(frame))
    return frame



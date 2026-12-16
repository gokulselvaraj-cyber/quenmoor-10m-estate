"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_allocation_period(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the liability allocation rows for one updated ts and tidy the column types."""
    query = (
        "SELECT allocation_no, liability_ref, updated_ts, broker_ref, quantity, contact_email "
        "FROM qnm.liability_allocation WHERE updated_ts = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_allocation_period: %d rows', len(frame))
    return frame


def load_liability_allocation_daily(conn, expiry_date: date) -> pd.DataFrame:
    """Read the liability allocation rows for one expiry date and tidy the column types."""
    query = (
        "SELECT allocation_no, liability_ref, updated_ts, broker_ref, quantity, contact_email "
        "FROM qnm.liability_allocation WHERE expiry_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_allocation_daily: %d rows', len(frame))
    return frame


def load_liability_allocation_open(conn, contact_email: str) -> pd.DataFrame:
    """Read the liability allocation rows for one contact email and tidy the column types."""
    query = (
        "SELECT allocation_no, liability_ref, updated_ts, broker_ref, quantity, contact_email "
        "FROM qnm.liability_allocation WHERE contact_email = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_allocation_open: %d rows', len(frame))
    return frame


def load_liability_allocation_daily_2(conn, container_count: int) -> pd.DataFrame:
    """Read the liability allocation rows for one container count and tidy the column types."""
    query = (
        "SELECT allocation_no, liability_ref, updated_ts, broker_ref, quantity, contact_email "
        "FROM qnm.liability_allocation WHERE container_count = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_allocation_daily_2: %d rows', len(frame))
    return frame



"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_adjuster_daily(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the inland adjuster rows for one created ts and tidy the column types."""
    query = (
        "SELECT adjuster_no, inland_ref, tax_amount, treaty_ref, insured_name, created_ts "
        "FROM qnm.inland_adjuster WHERE created_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_inland_adjuster_daily: %d rows', len(frame))
    return frame


def load_inland_adjuster_delta(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the inland adjuster rows for one created ts and tidy the column types."""
    query = (
        "SELECT adjuster_no, inland_ref, tax_amount, treaty_ref, insured_name, created_ts "
        "FROM qnm.inland_adjuster WHERE created_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_inland_adjuster_delta: %d rows', len(frame))
    return frame


def load_inland_adjuster_daily_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the inland adjuster rows for one expiry date and tidy the column types."""
    query = (
        "SELECT adjuster_no, inland_ref, tax_amount, treaty_ref, insured_name, created_ts "
        "FROM qnm.inland_adjuster WHERE expiry_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_inland_adjuster_daily_2: %d rows', len(frame))
    return frame



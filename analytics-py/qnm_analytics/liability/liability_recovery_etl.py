"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_recovery_open(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the liability recovery rows for one approved flag and tidy the column types."""
    query = (
        "SELECT recovery_no, liability_ref, port_of_loading, effective_date, updated_ts, approved_flag "
        "FROM qnm.liability_recovery WHERE approved_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_recovery_open: %d rows', len(frame))
    return frame


def load_liability_recovery_daily(conn, effective_date: date) -> pd.DataFrame:
    """Read the liability recovery rows for one effective date and tidy the column types."""
    query = (
        "SELECT recovery_no, liability_ref, port_of_loading, effective_date, updated_ts, approved_flag "
        "FROM qnm.liability_recovery WHERE effective_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_recovery_daily: %d rows', len(frame))
    return frame


def load_liability_recovery_daily_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the liability recovery rows for one updated ts and tidy the column types."""
    query = (
        "SELECT recovery_no, liability_ref, port_of_loading, effective_date, updated_ts, approved_flag "
        "FROM qnm.liability_recovery WHERE updated_ts = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_recovery_daily_2: %d rows', len(frame))
    return frame


def load_liability_recovery_period(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability recovery rows for one liability ref and tidy the column types."""
    query = (
        "SELECT recovery_no, liability_ref, port_of_loading, effective_date, updated_ts, approved_flag "
        "FROM qnm.liability_recovery WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_recovery_period: %d rows', len(frame))
    return frame


def load_liability_recovery_daily_3(conn, effective_date: date) -> pd.DataFrame:
    """Read the liability recovery rows for one effective date and tidy the column types."""
    query = (
        "SELECT recovery_no, liability_ref, port_of_loading, effective_date, updated_ts, approved_flag "
        "FROM qnm.liability_recovery WHERE effective_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_recovery_daily_3: %d rows', len(frame))
    return frame


def load_liability_recovery_delta(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the liability recovery rows for one updated ts and tidy the column types."""
    query = (
        "SELECT recovery_no, liability_ref, port_of_loading, effective_date, updated_ts, approved_flag "
        "FROM qnm.liability_recovery WHERE updated_ts = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_recovery_delta: %d rows', len(frame))
    return frame



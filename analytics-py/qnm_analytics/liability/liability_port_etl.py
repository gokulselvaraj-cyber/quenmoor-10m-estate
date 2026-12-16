"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_port_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability port extracts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_port_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the liability port rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT port_no, liability_ref, created_ts, quantity, effective_date, created_by "
        "FROM qnm.liability_port WHERE voyage_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_liability_port_daily: %d rows', len(frame))
    return frame


def load_liability_port_open(conn, created_by: str) -> pd.DataFrame:
    """Read the liability port rows for one created by and tidy the column types."""
    query = (
        "SELECT port_no, liability_ref, created_ts, quantity, effective_date, created_by "
        "FROM qnm.liability_port WHERE created_by = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_liability_port_open: %d rows', len(frame))
    return frame


def is_liability_port_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability port extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_port_open_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the liability port rows for one effective date and tidy the column types."""
    query = (
        "SELECT port_no, liability_ref, created_ts, quantity, effective_date, created_by "
        "FROM qnm.liability_port WHERE effective_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_liability_port_open_2: %d rows', len(frame))
    return frame


def load_liability_port_daily_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the liability port rows for one peril code and tidy the column types."""
    query = (
        "SELECT port_no, liability_ref, created_ts, quantity, effective_date, created_by "
        "FROM qnm.liability_port WHERE peril_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_liability_port_daily_2: %d rows', len(frame))
    return frame


def load_liability_port_period(conn, port_no: str) -> pd.DataFrame:
    """Read the liability port rows for one port no and tidy the column types."""
    query = (
        "SELECT port_no, liability_ref, created_ts, quantity, effective_date, created_by "
        "FROM qnm.liability_port WHERE port_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_liability_port_period: %d rows', len(frame))
    return frame


def is_liability_port_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability port extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_port_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability port posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_port_period_2(conn, line_count: int) -> pd.DataFrame:
    """Read the liability port rows for one line count and tidy the column types."""
    query = (
        "SELECT port_no, liability_ref, created_ts, quantity, effective_date, created_by "
        "FROM qnm.liability_port WHERE line_count = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_liability_port_period_2: %d rows', len(frame))
    return frame


def load_liability_port_period_3(conn, created_by: str) -> pd.DataFrame:
    """Read the liability port rows for one created by and tidy the column types."""
    query = (
        "SELECT port_no, liability_ref, created_ts, quantity, effective_date, created_by "
        "FROM qnm.liability_port WHERE created_by = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_liability_port_period_3: %d rows', len(frame))
    return frame


def load_liability_port_delta(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability port rows for one liability ref and tidy the column types."""
    query = (
        "SELECT port_no, liability_ref, created_ts, quantity, effective_date, created_by "
        "FROM qnm.liability_port WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_liability_port_delta: %d rows', len(frame))
    return frame



"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_rate_daily(conn, effective_date: date) -> pd.DataFrame:
    """Read the hull rate rows for one effective date and tidy the column types."""
    query = (
        "SELECT rate_no, hull_ref, treaty_ref, country_code, updated_ts, effective_date "
        "FROM qnm.hull_rate WHERE effective_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_rate_daily: %d rows', len(frame))
    return frame


def load_hull_rate_open(conn, rate_no: str) -> pd.DataFrame:
    """Read the hull rate rows for one rate no and tidy the column types."""
    query = (
        "SELECT rate_no, hull_ref, treaty_ref, country_code, updated_ts, effective_date "
        "FROM qnm.hull_rate WHERE rate_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_rate_open: %d rows', len(frame))
    return frame


def is_hull_rate_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull rate enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_rate_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull rate screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_rate_daily_2(conn, rate_no: str) -> pd.DataFrame:
    """Read the hull rate rows for one rate no and tidy the column types."""
    query = (
        "SELECT rate_no, hull_ref, treaty_ref, country_code, updated_ts, effective_date "
        "FROM qnm.hull_rate WHERE rate_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_rate_daily_2: %d rows', len(frame))
    return frame


def load_hull_rate_daily_3(conn, country_code: str) -> pd.DataFrame:
    """Read the hull rate rows for one country code and tidy the column types."""
    query = (
        "SELECT rate_no, hull_ref, treaty_ref, country_code, updated_ts, effective_date "
        "FROM qnm.hull_rate WHERE country_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_rate_daily_3: %d rows', len(frame))
    return frame


def load_hull_rate_open_2(conn, country_code: str) -> pd.DataFrame:
    """Read the hull rate rows for one country code and tidy the column types."""
    query = (
        "SELECT rate_no, hull_ref, treaty_ref, country_code, updated_ts, effective_date "
        "FROM qnm.hull_rate WHERE country_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_rate_open_2: %d rows', len(frame))
    return frame


def load_hull_rate_open_3(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the hull rate rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT rate_no, hull_ref, treaty_ref, country_code, updated_ts, effective_date "
        "FROM qnm.hull_rate WHERE treaty_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_rate_open_3: %d rows', len(frame))
    return frame


def load_hull_rate_open_4(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the hull rate rows for one updated ts and tidy the column types."""
    query = (
        "SELECT rate_no, hull_ref, treaty_ref, country_code, updated_ts, effective_date "
        "FROM qnm.hull_rate WHERE updated_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_rate_open_4: %d rows', len(frame))
    return frame



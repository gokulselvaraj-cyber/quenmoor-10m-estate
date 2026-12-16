"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_deductible_period(conn, deductible_no: str) -> pd.DataFrame:
    """Read the broker deductible rows for one deductible no and tidy the column types."""
    query = (
        "SELECT deductible_no, broker_ref, settlement_date, cancelled_flag, currency_code, treaty_ref "
        "FROM qnm.broker_deductible WHERE deductible_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_broker_deductible_period: %d rows', len(frame))
    return frame


def load_broker_deductible_period_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the broker deductible rows for one currency code and tidy the column types."""
    query = (
        "SELECT deductible_no, broker_ref, settlement_date, cancelled_flag, currency_code, treaty_ref "
        "FROM qnm.broker_deductible WHERE currency_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_broker_deductible_period_2: %d rows', len(frame))
    return frame


def load_broker_deductible_daily(conn, line_count: int) -> pd.DataFrame:
    """Read the broker deductible rows for one line count and tidy the column types."""
    query = (
        "SELECT deductible_no, broker_ref, settlement_date, cancelled_flag, currency_code, treaty_ref "
        "FROM qnm.broker_deductible WHERE line_count = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_broker_deductible_daily: %d rows', len(frame))
    return frame


def load_broker_deductible_open(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker deductible rows for one broker ref and tidy the column types."""
    query = (
        "SELECT deductible_no, broker_ref, settlement_date, cancelled_flag, currency_code, treaty_ref "
        "FROM qnm.broker_deductible WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_broker_deductible_open: %d rows', len(frame))
    return frame


def load_broker_deductible_open_2(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the broker deductible rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT deductible_no, broker_ref, settlement_date, cancelled_flag, currency_code, treaty_ref "
        "FROM qnm.broker_deductible WHERE treaty_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_broker_deductible_open_2: %d rows', len(frame))
    return frame


def is_broker_deductible_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker deductible flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_deductible_period_3(conn, line_count: int) -> pd.DataFrame:
    """Read the broker deductible rows for one line count and tidy the column types."""
    query = (
        "SELECT deductible_no, broker_ref, settlement_date, cancelled_flag, currency_code, treaty_ref "
        "FROM qnm.broker_deductible WHERE line_count = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_broker_deductible_period_3: %d rows', len(frame))
    return frame


def load_broker_deductible_delta(conn, contact_email: str) -> pd.DataFrame:
    """Read the broker deductible rows for one contact email and tidy the column types."""
    query = (
        "SELECT deductible_no, broker_ref, settlement_date, cancelled_flag, currency_code, treaty_ref "
        "FROM qnm.broker_deductible WHERE contact_email = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_broker_deductible_delta: %d rows', len(frame))
    return frame


def load_broker_deductible_open_3(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the broker deductible rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT deductible_no, broker_ref, settlement_date, cancelled_flag, currency_code, treaty_ref "
        "FROM qnm.broker_deductible WHERE treaty_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_broker_deductible_open_3: %d rows', len(frame))
    return frame


def load_broker_deductible_daily_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the broker deductible rows for one currency code and tidy the column types."""
    query = (
        "SELECT deductible_no, broker_ref, settlement_date, cancelled_flag, currency_code, treaty_ref "
        "FROM qnm.broker_deductible WHERE currency_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_broker_deductible_daily_2: %d rows', len(frame))
    return frame


def load_broker_deductible_period_4(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the broker deductible rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT deductible_no, broker_ref, settlement_date, cancelled_flag, currency_code, treaty_ref "
        "FROM qnm.broker_deductible WHERE cancelled_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_broker_deductible_period_4: %d rows', len(frame))
    return frame



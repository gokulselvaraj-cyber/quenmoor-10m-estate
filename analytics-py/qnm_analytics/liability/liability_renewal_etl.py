"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_renewal_delta(conn, status_code: str) -> pd.DataFrame:
    """Read the liability renewal rows for one status code and tidy the column types."""
    query = (
        "SELECT renewal_no, liability_ref, broker_ref, country_code, container_count, priority "
        "FROM qnm.liability_renewal WHERE status_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_liability_renewal_delta: %d rows', len(frame))
    return frame


def load_liability_renewal_period(conn, country_code: str) -> pd.DataFrame:
    """Read the liability renewal rows for one country code and tidy the column types."""
    query = (
        "SELECT renewal_no, liability_ref, broker_ref, country_code, container_count, priority "
        "FROM qnm.liability_renewal WHERE country_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_liability_renewal_period: %d rows', len(frame))
    return frame


def load_liability_renewal_delta_2(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability renewal rows for one liability ref and tidy the column types."""
    query = (
        "SELECT renewal_no, liability_ref, broker_ref, country_code, container_count, priority "
        "FROM qnm.liability_renewal WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    log.info('load_liability_renewal_delta_2: %d rows', len(frame))
    return frame


def load_liability_renewal_period_2(conn, status_code: str) -> pd.DataFrame:
    """Read the liability renewal rows for one status code and tidy the column types."""
    query = (
        "SELECT renewal_no, liability_ref, broker_ref, country_code, container_count, priority "
        "FROM qnm.liability_renewal WHERE status_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_liability_renewal_period_2: %d rows', len(frame))
    return frame


def load_liability_renewal_open(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the liability renewal rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT renewal_no, liability_ref, broker_ref, country_code, container_count, priority "
        "FROM qnm.liability_renewal WHERE deductible_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    log.info('load_liability_renewal_open: %d rows', len(frame))
    return frame


def load_liability_renewal_delta_3(conn, country_code: str) -> pd.DataFrame:
    """Read the liability renewal rows for one country code and tidy the column types."""
    query = (
        "SELECT renewal_no, liability_ref, broker_ref, country_code, container_count, priority "
        "FROM qnm.liability_renewal WHERE country_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_liability_renewal_delta_3: %d rows', len(frame))
    return frame


def load_liability_renewal_period_3(conn, currency_code: str) -> pd.DataFrame:
    """Read the liability renewal rows for one currency code and tidy the column types."""
    query = (
        "SELECT renewal_no, liability_ref, broker_ref, country_code, container_count, priority "
        "FROM qnm.liability_renewal WHERE currency_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_liability_renewal_period_3: %d rows', len(frame))
    return frame


def is_liability_renewal_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability renewal flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_renewal_open_2(conn, renewal_no: str) -> pd.DataFrame:
    """Read the liability renewal rows for one renewal no and tidy the column types."""
    query = (
        "SELECT renewal_no, liability_ref, broker_ref, country_code, container_count, priority "
        "FROM qnm.liability_renewal WHERE renewal_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(renewal_no,))
    log.info('load_liability_renewal_open_2: %d rows', len(frame))
    return frame


def load_liability_renewal_delta_4(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability renewal rows for one liability ref and tidy the column types."""
    query = (
        "SELECT renewal_no, liability_ref, broker_ref, country_code, container_count, priority "
        "FROM qnm.liability_renewal WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    log.info('load_liability_renewal_delta_4: %d rows', len(frame))
    return frame


def load_liability_renewal_period_4(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the liability renewal rows for one rate pct and tidy the column types."""
    query = (
        "SELECT renewal_no, liability_ref, broker_ref, country_code, container_count, priority "
        "FROM qnm.liability_renewal WHERE rate_pct = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    log.info('load_liability_renewal_period_4: %d rows', len(frame))
    return frame


def load_liability_renewal_period_5(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the liability renewal rows for one rate pct and tidy the column types."""
    query = (
        "SELECT renewal_no, liability_ref, broker_ref, country_code, container_count, priority "
        "FROM qnm.liability_renewal WHERE rate_pct = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    log.info('load_liability_renewal_period_5: %d rows', len(frame))
    return frame


def load_liability_renewal_delta_5(conn, country_code: str) -> pd.DataFrame:
    """Read the liability renewal rows for one country code and tidy the column types."""
    query = (
        "SELECT renewal_no, liability_ref, broker_ref, country_code, container_count, priority "
        "FROM qnm.liability_renewal WHERE country_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_liability_renewal_delta_5: %d rows', len(frame))
    return frame


def load_liability_renewal_daily(conn, container_count: int) -> pd.DataFrame:
    """Read the liability renewal rows for one container count and tidy the column types."""
    query = (
        "SELECT renewal_no, liability_ref, broker_ref, country_code, container_count, priority "
        "FROM qnm.liability_renewal WHERE container_count = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_liability_renewal_daily: %d rows', len(frame))
    return frame


def load_liability_renewal_daily_2(conn, status_code: str) -> pd.DataFrame:
    """Read the liability renewal rows for one status code and tidy the column types."""
    query = (
        "SELECT renewal_no, liability_ref, broker_ref, country_code, container_count, priority "
        "FROM qnm.liability_renewal WHERE status_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_liability_renewal_daily_2: %d rows', len(frame))
    return frame



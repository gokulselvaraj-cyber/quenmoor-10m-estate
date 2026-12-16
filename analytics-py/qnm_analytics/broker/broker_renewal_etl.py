"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_renewal_period(conn, country_code: str) -> pd.DataFrame:
    """Read the broker renewal rows for one country code and tidy the column types."""
    query = (
        "SELECT renewal_no, broker_ref, country_code, deductible_amount, peril_code, remarks "
        "FROM qnm.broker_renewal WHERE country_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_renewal_period: %d rows', len(frame))
    return frame


def load_broker_renewal_daily(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the broker renewal rows for one updated ts and tidy the column types."""
    query = (
        "SELECT renewal_no, broker_ref, country_code, deductible_amount, peril_code, remarks "
        "FROM qnm.broker_renewal WHERE updated_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_renewal_daily: %d rows', len(frame))
    return frame


def load_broker_renewal_open(conn, renewal_no: str) -> pd.DataFrame:
    """Read the broker renewal rows for one renewal no and tidy the column types."""
    query = (
        "SELECT renewal_no, broker_ref, country_code, deductible_amount, peril_code, remarks "
        "FROM qnm.broker_renewal WHERE renewal_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(renewal_no,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_renewal_open: %d rows', len(frame))
    return frame


def load_broker_renewal_period_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker renewal rows for one broker ref and tidy the column types."""
    query = (
        "SELECT renewal_no, broker_ref, country_code, deductible_amount, peril_code, remarks "
        "FROM qnm.broker_renewal WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_renewal_period_2: %d rows', len(frame))
    return frame


def is_broker_renewal_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker renewal reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_renewal_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker renewal posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_renewal_delta(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker renewal rows for one broker ref and tidy the column types."""
    query = (
        "SELECT renewal_no, broker_ref, country_code, deductible_amount, peril_code, remarks "
        "FROM qnm.broker_renewal WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_renewal_delta: %d rows', len(frame))
    return frame


def load_broker_renewal_period_3(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the broker renewal rows for one gross amount and tidy the column types."""
    query = (
        "SELECT renewal_no, broker_ref, country_code, deductible_amount, peril_code, remarks "
        "FROM qnm.broker_renewal WHERE gross_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_renewal_period_3: %d rows', len(frame))
    return frame


def load_broker_renewal_period_4(conn, country_code: str) -> pd.DataFrame:
    """Read the broker renewal rows for one country code and tidy the column types."""
    query = (
        "SELECT renewal_no, broker_ref, country_code, deductible_amount, peril_code, remarks "
        "FROM qnm.broker_renewal WHERE country_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_renewal_period_4: %d rows', len(frame))
    return frame


def load_broker_renewal_daily_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the broker renewal rows for one gross amount and tidy the column types."""
    query = (
        "SELECT renewal_no, broker_ref, country_code, deductible_amount, peril_code, remarks "
        "FROM qnm.broker_renewal WHERE gross_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_renewal_daily_2: %d rows', len(frame))
    return frame


def load_broker_renewal_period_5(conn, expiry_date: date) -> pd.DataFrame:
    """Read the broker renewal rows for one expiry date and tidy the column types."""
    query = (
        "SELECT renewal_no, broker_ref, country_code, deductible_amount, peril_code, remarks "
        "FROM qnm.broker_renewal WHERE expiry_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_renewal_period_5: %d rows', len(frame))
    return frame


def load_broker_renewal_delta_2(conn, country_code: str) -> pd.DataFrame:
    """Read the broker renewal rows for one country code and tidy the column types."""
    query = (
        "SELECT renewal_no, broker_ref, country_code, deductible_amount, peril_code, remarks "
        "FROM qnm.broker_renewal WHERE country_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_renewal_delta_2: %d rows', len(frame))
    return frame



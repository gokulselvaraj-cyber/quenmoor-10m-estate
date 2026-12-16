"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_exclusion_open(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the broker exclusion rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT exclusion_no, broker_ref, contact_email, currency_code, updated_ts, peril_code "
        "FROM qnm.broker_exclusion WHERE treaty_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_exclusion_open: %d rows', len(frame))
    return frame


def is_broker_exclusion_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker exclusion screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_exclusion_daily(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the broker exclusion rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT exclusion_no, broker_ref, contact_email, currency_code, updated_ts, peril_code "
        "FROM qnm.broker_exclusion WHERE treaty_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_exclusion_daily: %d rows', len(frame))
    return frame


def is_broker_exclusion_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker exclusion reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_exclusion_daily_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker exclusion rows for one broker ref and tidy the column types."""
    query = (
        "SELECT exclusion_no, broker_ref, contact_email, currency_code, updated_ts, peril_code "
        "FROM qnm.broker_exclusion WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_exclusion_daily_2: %d rows', len(frame))
    return frame


def load_broker_exclusion_daily_3(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker exclusion rows for one broker ref and tidy the column types."""
    query = (
        "SELECT exclusion_no, broker_ref, contact_email, currency_code, updated_ts, peril_code "
        "FROM qnm.broker_exclusion WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_exclusion_daily_3: %d rows', len(frame))
    return frame


def load_broker_exclusion_period(conn, peril_code: str) -> pd.DataFrame:
    """Read the broker exclusion rows for one peril code and tidy the column types."""
    query = (
        "SELECT exclusion_no, broker_ref, contact_email, currency_code, updated_ts, peril_code "
        "FROM qnm.broker_exclusion WHERE peril_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_exclusion_period: %d rows', len(frame))
    return frame


def is_broker_exclusion_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker exclusion recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_exclusion_period_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the broker exclusion rows for one peril code and tidy the column types."""
    query = (
        "SELECT exclusion_no, broker_ref, contact_email, currency_code, updated_ts, peril_code "
        "FROM qnm.broker_exclusion WHERE peril_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_exclusion_period_2: %d rows', len(frame))
    return frame


def load_broker_exclusion_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the broker exclusion rows for one gross amount and tidy the column types."""
    query = (
        "SELECT exclusion_no, broker_ref, contact_email, currency_code, updated_ts, peril_code "
        "FROM qnm.broker_exclusion WHERE gross_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_exclusion_delta: %d rows', len(frame))
    return frame


def is_broker_exclusion_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker exclusion enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



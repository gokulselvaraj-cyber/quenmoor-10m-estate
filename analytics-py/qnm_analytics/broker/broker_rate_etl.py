"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_rate_delta(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the broker rate rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT rate_no, broker_ref, surveyor_ref, cancelled_flag, updated_ts, line_count "
        "FROM qnm.broker_rate WHERE surveyor_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_rate_delta: %d rows', len(frame))
    return frame


def load_broker_rate_delta_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the broker rate rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT rate_no, broker_ref, surveyor_ref, cancelled_flag, updated_ts, line_count "
        "FROM qnm.broker_rate WHERE surveyor_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_rate_delta_2: %d rows', len(frame))
    return frame


def load_broker_rate_delta_3(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the broker rate rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT rate_no, broker_ref, surveyor_ref, cancelled_flag, updated_ts, line_count "
        "FROM qnm.broker_rate WHERE treaty_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_rate_delta_3: %d rows', len(frame))
    return frame


def is_broker_rate_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker rate allocates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_rate_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker rate screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_rate_daily(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the broker rate rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT rate_no, broker_ref, surveyor_ref, cancelled_flag, updated_ts, line_count "
        "FROM qnm.broker_rate WHERE deductible_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_rate_daily: %d rows', len(frame))
    return frame


def is_broker_rate_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker rate posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_rate_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker rate re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_rate_delta_4(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the broker rate rows for one updated ts and tidy the column types."""
    query = (
        "SELECT rate_no, broker_ref, surveyor_ref, cancelled_flag, updated_ts, line_count "
        "FROM qnm.broker_rate WHERE updated_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_rate_delta_4: %d rows', len(frame))
    return frame


def load_broker_rate_open(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the broker rate rows for one updated ts and tidy the column types."""
    query = (
        "SELECT rate_no, broker_ref, surveyor_ref, cancelled_flag, updated_ts, line_count "
        "FROM qnm.broker_rate WHERE updated_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_rate_open: %d rows', len(frame))
    return frame


def load_broker_rate_delta_5(conn, line_count: int) -> pd.DataFrame:
    """Read the broker rate rows for one line count and tidy the column types."""
    query = (
        "SELECT rate_no, broker_ref, surveyor_ref, cancelled_flag, updated_ts, line_count "
        "FROM qnm.broker_rate WHERE line_count = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_rate_delta_5: %d rows', len(frame))
    return frame


def is_broker_rate_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker rate approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_rate_open_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the broker rate rows for one effective date and tidy the column types."""
    query = (
        "SELECT rate_no, broker_ref, surveyor_ref, cancelled_flag, updated_ts, line_count "
        "FROM qnm.broker_rate WHERE effective_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_rate_open_2: %d rows', len(frame))
    return frame


def load_broker_rate_open_3(conn, created_by: str) -> pd.DataFrame:
    """Read the broker rate rows for one created by and tidy the column types."""
    query = (
        "SELECT rate_no, broker_ref, surveyor_ref, cancelled_flag, updated_ts, line_count "
        "FROM qnm.broker_rate WHERE created_by = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_rate_open_3: %d rows', len(frame))
    return frame



"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_reserve_open(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland reserve rows for one inland ref and tidy the column types."""
    query = (
        "SELECT reserve_no, inland_ref, updated_ts, quantity, cancelled_flag, priority "
        "FROM qnm.inland_reserve WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_reserve_open: %d rows', len(frame))
    return frame


def is_inland_reserve_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland reserve reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_reserve_open_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the inland reserve rows for one peril code and tidy the column types."""
    query = (
        "SELECT reserve_no, inland_ref, updated_ts, quantity, cancelled_flag, priority "
        "FROM qnm.inland_reserve WHERE peril_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_reserve_open_2: %d rows', len(frame))
    return frame


def load_inland_reserve_open_3(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the inland reserve rows for one tax amount and tidy the column types."""
    query = (
        "SELECT reserve_no, inland_ref, updated_ts, quantity, cancelled_flag, priority "
        "FROM qnm.inland_reserve WHERE tax_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_reserve_open_3: %d rows', len(frame))
    return frame


def load_inland_reserve_daily(conn, expiry_date: date) -> pd.DataFrame:
    """Read the inland reserve rows for one expiry date and tidy the column types."""
    query = (
        "SELECT reserve_no, inland_ref, updated_ts, quantity, cancelled_flag, priority "
        "FROM qnm.inland_reserve WHERE expiry_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_reserve_daily: %d rows', len(frame))
    return frame


def is_inland_reserve_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland reserve loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_reserve_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland reserve archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_reserve_delta(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the inland reserve rows for one tax amount and tidy the column types."""
    query = (
        "SELECT reserve_no, inland_ref, updated_ts, quantity, cancelled_flag, priority "
        "FROM qnm.inland_reserve WHERE tax_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_reserve_delta: %d rows', len(frame))
    return frame


def is_inland_reserve_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland reserve recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_reserve_period(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the inland reserve rows for one sum insured and tidy the column types."""
    query = (
        "SELECT reserve_no, inland_ref, updated_ts, quantity, cancelled_flag, priority "
        "FROM qnm.inland_reserve WHERE sum_insured = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_reserve_period: %d rows', len(frame))
    return frame


def is_inland_reserve_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland reserve loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



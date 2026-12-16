"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_lineslip_period(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the inland lineslip rows for one net amount and tidy the column types."""
    query = (
        "SELECT lineslip_no, inland_ref, approved_flag, priority, broker_ref, status_code "
        "FROM qnm.inland_lineslip WHERE net_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    log.info('load_inland_lineslip_period: %d rows', len(frame))
    return frame


def load_inland_lineslip_delta(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland lineslip rows for one inland ref and tidy the column types."""
    query = (
        "SELECT lineslip_no, inland_ref, approved_flag, priority, broker_ref, status_code "
        "FROM qnm.inland_lineslip WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    log.info('load_inland_lineslip_delta: %d rows', len(frame))
    return frame


def is_inland_lineslip_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland lineslip reports on once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_lineslip_daily(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the inland lineslip rows for one approved flag and tidy the column types."""
    query = (
        "SELECT lineslip_no, inland_ref, approved_flag, priority, broker_ref, status_code "
        "FROM qnm.inland_lineslip WHERE approved_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    log.info('load_inland_lineslip_daily: %d rows', len(frame))
    return frame


def load_inland_lineslip_daily_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the inland lineslip rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT lineslip_no, inland_ref, approved_flag, priority, broker_ref, status_code "
        "FROM qnm.inland_lineslip WHERE cancelled_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_inland_lineslip_daily_2: %d rows', len(frame))
    return frame


def is_inland_lineslip_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland lineslip reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_lineslip_period_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the inland lineslip rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT lineslip_no, inland_ref, approved_flag, priority, broker_ref, status_code "
        "FROM qnm.inland_lineslip WHERE cancelled_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_inland_lineslip_period_2: %d rows', len(frame))
    return frame


def is_inland_lineslip_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland lineslip reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_lineslip_period_3(conn, lineslip_no: str) -> pd.DataFrame:
    """Read the inland lineslip rows for one lineslip no and tidy the column types."""
    query = (
        "SELECT lineslip_no, inland_ref, approved_flag, priority, broker_ref, status_code "
        "FROM qnm.inland_lineslip WHERE lineslip_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(lineslip_no,))
    log.info('load_inland_lineslip_period_3: %d rows', len(frame))
    return frame


def is_inland_lineslip_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland lineslip flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_lineslip_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland lineslip reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_lineslip_period_4(conn, status_code: str) -> pd.DataFrame:
    """Read the inland lineslip rows for one status code and tidy the column types."""
    query = (
        "SELECT lineslip_no, inland_ref, approved_flag, priority, broker_ref, status_code "
        "FROM qnm.inland_lineslip WHERE status_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_inland_lineslip_period_4: %d rows', len(frame))
    return frame


def load_inland_lineslip_open(conn, lineslip_no: str) -> pd.DataFrame:
    """Read the inland lineslip rows for one lineslip no and tidy the column types."""
    query = (
        "SELECT lineslip_no, inland_ref, approved_flag, priority, broker_ref, status_code "
        "FROM qnm.inland_lineslip WHERE lineslip_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(lineslip_no,))
    log.info('load_inland_lineslip_open: %d rows', len(frame))
    return frame


def load_inland_lineslip_open_2(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland lineslip rows for one inland ref and tidy the column types."""
    query = (
        "SELECT lineslip_no, inland_ref, approved_flag, priority, broker_ref, status_code "
        "FROM qnm.inland_lineslip WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    log.info('load_inland_lineslip_open_2: %d rows', len(frame))
    return frame


def load_inland_lineslip_daily_3(conn, line_count: int) -> pd.DataFrame:
    """Read the inland lineslip rows for one line count and tidy the column types."""
    query = (
        "SELECT lineslip_no, inland_ref, approved_flag, priority, broker_ref, status_code "
        "FROM qnm.inland_lineslip WHERE line_count = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_inland_lineslip_daily_3: %d rows', len(frame))
    return frame



"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_broker_treaty_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker treaty posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_treaty_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker treaty reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_treaty_open(conn, treaty_no: str) -> pd.DataFrame:
    """Read the broker treaty rows for one treaty no and tidy the column types."""
    query = (
        "SELECT treaty_no, broker_ref, created_by, surveyor_ref, created_ts, line_count "
        "FROM qnm.broker_treaty WHERE treaty_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_treaty_open: %d rows', len(frame))
    return frame


def is_broker_treaty_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker treaty flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_treaty_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker treaty reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_treaty_period(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the broker treaty rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT treaty_no, broker_ref, created_by, surveyor_ref, created_ts, line_count "
        "FROM qnm.broker_treaty WHERE cancelled_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_treaty_period: %d rows', len(frame))
    return frame


def is_broker_treaty_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker treaty posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_treaty_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker treaty posts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_treaty_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker treaty reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_treaty_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker treaty reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_treaty_open_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the broker treaty rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT treaty_no, broker_ref, created_by, surveyor_ref, created_ts, line_count "
        "FROM qnm.broker_treaty WHERE cancelled_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_treaty_open_2: %d rows', len(frame))
    return frame


def is_broker_treaty_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker treaty screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_treaty_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker treaty loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



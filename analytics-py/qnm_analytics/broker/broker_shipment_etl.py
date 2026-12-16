"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_shipment_period(conn, line_count: int) -> pd.DataFrame:
    """Read the broker shipment rows for one line count and tidy the column types."""
    query = (
        "SELECT shipment_no, broker_ref, peril_code, surveyor_ref, cancelled_flag, priority "
        "FROM qnm.broker_shipment WHERE line_count = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_broker_shipment_period: %d rows', len(frame))
    return frame


def load_broker_shipment_open(conn, expiry_date: date) -> pd.DataFrame:
    """Read the broker shipment rows for one expiry date and tidy the column types."""
    query = (
        "SELECT shipment_no, broker_ref, peril_code, surveyor_ref, cancelled_flag, priority "
        "FROM qnm.broker_shipment WHERE expiry_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    log.info('load_broker_shipment_open: %d rows', len(frame))
    return frame


def load_broker_shipment_daily(conn, priority: int) -> pd.DataFrame:
    """Read the broker shipment rows for one priority and tidy the column types."""
    query = (
        "SELECT shipment_no, broker_ref, peril_code, surveyor_ref, cancelled_flag, priority "
        "FROM qnm.broker_shipment WHERE priority = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_broker_shipment_daily: %d rows', len(frame))
    return frame


def is_broker_shipment_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker shipment reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_shipment_delta(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the broker shipment rows for one net amount and tidy the column types."""
    query = (
        "SELECT shipment_no, broker_ref, peril_code, surveyor_ref, cancelled_flag, priority "
        "FROM qnm.broker_shipment WHERE net_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    log.info('load_broker_shipment_delta: %d rows', len(frame))
    return frame


def load_broker_shipment_delta_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the broker shipment rows for one peril code and tidy the column types."""
    query = (
        "SELECT shipment_no, broker_ref, peril_code, surveyor_ref, cancelled_flag, priority "
        "FROM qnm.broker_shipment WHERE peril_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    log.info('load_broker_shipment_delta_2: %d rows', len(frame))
    return frame


def load_broker_shipment_daily_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the broker shipment rows for one expiry date and tidy the column types."""
    query = (
        "SELECT shipment_no, broker_ref, peril_code, surveyor_ref, cancelled_flag, priority "
        "FROM qnm.broker_shipment WHERE expiry_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    log.info('load_broker_shipment_daily_2: %d rows', len(frame))
    return frame


def load_broker_shipment_delta_3(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the broker shipment rows for one net amount and tidy the column types."""
    query = (
        "SELECT shipment_no, broker_ref, peril_code, surveyor_ref, cancelled_flag, priority "
        "FROM qnm.broker_shipment WHERE net_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    log.info('load_broker_shipment_delta_3: %d rows', len(frame))
    return frame


def is_broker_shipment_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker shipment screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_shipment_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker shipment approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_shipment_period_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the broker shipment rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT shipment_no, broker_ref, peril_code, surveyor_ref, cancelled_flag, priority "
        "FROM qnm.broker_shipment WHERE surveyor_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_broker_shipment_period_2: %d rows', len(frame))
    return frame


def is_broker_shipment_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker shipment loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_shipment_daily_3(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the broker shipment rows for one tax amount and tidy the column types."""
    query = (
        "SELECT shipment_no, broker_ref, peril_code, surveyor_ref, cancelled_flag, priority "
        "FROM qnm.broker_shipment WHERE tax_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    log.info('load_broker_shipment_daily_3: %d rows', len(frame))
    return frame


def load_broker_shipment_period_3(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the broker shipment rows for one tax amount and tidy the column types."""
    query = (
        "SELECT shipment_no, broker_ref, peril_code, surveyor_ref, cancelled_flag, priority "
        "FROM qnm.broker_shipment WHERE tax_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    log.info('load_broker_shipment_period_3: %d rows', len(frame))
    return frame


def is_broker_shipment_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker shipment posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_cancellation_open(conn, line_count: int) -> pd.DataFrame:
    """Read the broker cancellation rows for one line count and tidy the column types."""
    query = (
        "SELECT cancellation_no, broker_ref, currency_code, created_by, lien_flag, remarks "
        "FROM qnm.broker_cancellation WHERE line_count = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_broker_cancellation_open: %d rows', len(frame))
    return frame


def load_broker_cancellation_daily(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the broker cancellation rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT cancellation_no, broker_ref, currency_code, created_by, lien_flag, remarks "
        "FROM qnm.broker_cancellation WHERE port_of_discharge = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_broker_cancellation_daily: %d rows', len(frame))
    return frame


def is_broker_cancellation_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker cancellation reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_cancellation_delta(conn, currency_code: str) -> pd.DataFrame:
    """Read the broker cancellation rows for one currency code and tidy the column types."""
    query = (
        "SELECT cancellation_no, broker_ref, currency_code, created_by, lien_flag, remarks "
        "FROM qnm.broker_cancellation WHERE currency_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_broker_cancellation_delta: %d rows', len(frame))
    return frame


def load_broker_cancellation_delta_2(conn, remarks: str) -> pd.DataFrame:
    """Read the broker cancellation rows for one remarks and tidy the column types."""
    query = (
        "SELECT cancellation_no, broker_ref, currency_code, created_by, lien_flag, remarks "
        "FROM qnm.broker_cancellation WHERE remarks = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_broker_cancellation_delta_2: %d rows', len(frame))
    return frame


def load_broker_cancellation_period(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the broker cancellation rows for one gross amount and tidy the column types."""
    query = (
        "SELECT cancellation_no, broker_ref, currency_code, created_by, lien_flag, remarks "
        "FROM qnm.broker_cancellation WHERE gross_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    log.info('load_broker_cancellation_period: %d rows', len(frame))
    return frame


def load_broker_cancellation_daily_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the broker cancellation rows for one lien flag and tidy the column types."""
    query = (
        "SELECT cancellation_no, broker_ref, currency_code, created_by, lien_flag, remarks "
        "FROM qnm.broker_cancellation WHERE lien_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_broker_cancellation_daily_2: %d rows', len(frame))
    return frame


def load_broker_cancellation_delta_3(conn, cancellation_no: str) -> pd.DataFrame:
    """Read the broker cancellation rows for one cancellation no and tidy the column types."""
    query = (
        "SELECT cancellation_no, broker_ref, currency_code, created_by, lien_flag, remarks "
        "FROM qnm.broker_cancellation WHERE cancellation_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancellation_no,))
    log.info('load_broker_cancellation_delta_3: %d rows', len(frame))
    return frame


def load_broker_cancellation_daily_3(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the broker cancellation rows for one lien flag and tidy the column types."""
    query = (
        "SELECT cancellation_no, broker_ref, currency_code, created_by, lien_flag, remarks "
        "FROM qnm.broker_cancellation WHERE lien_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_broker_cancellation_daily_3: %d rows', len(frame))
    return frame


def load_broker_cancellation_delta_4(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the broker cancellation rows for one gross amount and tidy the column types."""
    query = (
        "SELECT cancellation_no, broker_ref, currency_code, created_by, lien_flag, remarks "
        "FROM qnm.broker_cancellation WHERE gross_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    log.info('load_broker_cancellation_delta_4: %d rows', len(frame))
    return frame


def load_broker_cancellation_daily_4(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the broker cancellation rows for one gross amount and tidy the column types."""
    query = (
        "SELECT cancellation_no, broker_ref, currency_code, created_by, lien_flag, remarks "
        "FROM qnm.broker_cancellation WHERE gross_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    log.info('load_broker_cancellation_daily_4: %d rows', len(frame))
    return frame


def load_broker_cancellation_open_2(conn, created_by: str) -> pd.DataFrame:
    """Read the broker cancellation rows for one created by and tidy the column types."""
    query = (
        "SELECT cancellation_no, broker_ref, currency_code, created_by, lien_flag, remarks "
        "FROM qnm.broker_cancellation WHERE created_by = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_broker_cancellation_open_2: %d rows', len(frame))
    return frame


def load_broker_cancellation_daily_5(conn, created_by: str) -> pd.DataFrame:
    """Read the broker cancellation rows for one created by and tidy the column types."""
    query = (
        "SELECT cancellation_no, broker_ref, currency_code, created_by, lien_flag, remarks "
        "FROM qnm.broker_cancellation WHERE created_by = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_broker_cancellation_daily_5: %d rows', len(frame))
    return frame


def is_broker_cancellation_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker cancellation re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_cancellation_daily_6(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the broker cancellation rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT cancellation_no, broker_ref, currency_code, created_by, lien_flag, remarks "
        "FROM qnm.broker_cancellation WHERE port_of_discharge = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_broker_cancellation_daily_6: %d rows', len(frame))
    return frame



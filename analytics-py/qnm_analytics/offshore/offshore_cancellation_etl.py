"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_cancellation_daily(conn, cancellation_no: str) -> pd.DataFrame:
    """Read the offshore cancellation rows for one cancellation no and tidy the column types."""
    query = (
        "SELECT cancellation_no, offshore_ref, port_of_discharge, peril_code, priority, approved_flag "
        "FROM qnm.offshore_cancellation WHERE cancellation_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancellation_no,))
    log.info('load_offshore_cancellation_daily: %d rows', len(frame))
    return frame


def load_offshore_cancellation_daily_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the offshore cancellation rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT cancellation_no, offshore_ref, port_of_discharge, peril_code, priority, approved_flag "
        "FROM qnm.offshore_cancellation WHERE port_of_discharge = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_offshore_cancellation_daily_2: %d rows', len(frame))
    return frame


def load_offshore_cancellation_daily_3(conn, cancellation_no: str) -> pd.DataFrame:
    """Read the offshore cancellation rows for one cancellation no and tidy the column types."""
    query = (
        "SELECT cancellation_no, offshore_ref, port_of_discharge, peril_code, priority, approved_flag "
        "FROM qnm.offshore_cancellation WHERE cancellation_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancellation_no,))
    log.info('load_offshore_cancellation_daily_3: %d rows', len(frame))
    return frame


def is_offshore_cancellation_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore cancellation approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_cancellation_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore cancellation flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_cancellation_daily_4(conn, peril_code: str) -> pd.DataFrame:
    """Read the offshore cancellation rows for one peril code and tidy the column types."""
    query = (
        "SELECT cancellation_no, offshore_ref, port_of_discharge, peril_code, priority, approved_flag "
        "FROM qnm.offshore_cancellation WHERE peril_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    log.info('load_offshore_cancellation_daily_4: %d rows', len(frame))
    return frame


def is_offshore_cancellation_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore cancellation re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_cancellation_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore cancellation flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_cancellation_open(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the offshore cancellation rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT cancellation_no, offshore_ref, port_of_discharge, peril_code, priority, approved_flag "
        "FROM qnm.offshore_cancellation WHERE port_of_discharge = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_offshore_cancellation_open: %d rows', len(frame))
    return frame


def load_offshore_cancellation_open_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the offshore cancellation rows for one contact email and tidy the column types."""
    query = (
        "SELECT cancellation_no, offshore_ref, port_of_discharge, peril_code, priority, approved_flag "
        "FROM qnm.offshore_cancellation WHERE contact_email = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_offshore_cancellation_open_2: %d rows', len(frame))
    return frame


def is_offshore_cancellation_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore cancellation reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_cancellation_period(conn, expiry_date: date) -> pd.DataFrame:
    """Read the offshore cancellation rows for one expiry date and tidy the column types."""
    query = (
        "SELECT cancellation_no, offshore_ref, port_of_discharge, peril_code, priority, approved_flag "
        "FROM qnm.offshore_cancellation WHERE expiry_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    log.info('load_offshore_cancellation_period: %d rows', len(frame))
    return frame


def load_offshore_cancellation_period_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the offshore cancellation rows for one expiry date and tidy the column types."""
    query = (
        "SELECT cancellation_no, offshore_ref, port_of_discharge, peril_code, priority, approved_flag "
        "FROM qnm.offshore_cancellation WHERE expiry_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    log.info('load_offshore_cancellation_period_2: %d rows', len(frame))
    return frame



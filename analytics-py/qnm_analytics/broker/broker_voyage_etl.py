"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_voyage_delta(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the broker voyage rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT voyage_no, broker_ref, cancelled_flag, settlement_date, gross_amount, surveyor_ref "
        "FROM qnm.broker_voyage WHERE surveyor_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_voyage_delta: %d rows', len(frame))
    return frame


def load_broker_voyage_daily(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the broker voyage rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT voyage_no, broker_ref, cancelled_flag, settlement_date, gross_amount, surveyor_ref "
        "FROM qnm.broker_voyage WHERE surveyor_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_voyage_daily: %d rows', len(frame))
    return frame


def load_broker_voyage_daily_2(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the broker voyage rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT voyage_no, broker_ref, cancelled_flag, settlement_date, gross_amount, surveyor_ref "
        "FROM qnm.broker_voyage WHERE treaty_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_voyage_daily_2: %d rows', len(frame))
    return frame


def is_broker_voyage_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker voyage enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_voyage_daily_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the broker voyage rows for one contact email and tidy the column types."""
    query = (
        "SELECT voyage_no, broker_ref, cancelled_flag, settlement_date, gross_amount, surveyor_ref "
        "FROM qnm.broker_voyage WHERE contact_email = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_voyage_daily_3: %d rows', len(frame))
    return frame


def load_broker_voyage_delta_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker voyage rows for one broker ref and tidy the column types."""
    query = (
        "SELECT voyage_no, broker_ref, cancelled_flag, settlement_date, gross_amount, surveyor_ref "
        "FROM qnm.broker_voyage WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_voyage_delta_2: %d rows', len(frame))
    return frame


def is_broker_voyage_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker voyage loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_voyage_delta_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the broker voyage rows for one settlement date and tidy the column types."""
    query = (
        "SELECT voyage_no, broker_ref, cancelled_flag, settlement_date, gross_amount, surveyor_ref "
        "FROM qnm.broker_voyage WHERE settlement_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_voyage_delta_3: %d rows', len(frame))
    return frame


def load_broker_voyage_period(conn, voyage_no: str) -> pd.DataFrame:
    """Read the broker voyage rows for one voyage no and tidy the column types."""
    query = (
        "SELECT voyage_no, broker_ref, cancelled_flag, settlement_date, gross_amount, surveyor_ref "
        "FROM qnm.broker_voyage WHERE voyage_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_voyage_period: %d rows', len(frame))
    return frame


def load_broker_voyage_period_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the broker voyage rows for one gross amount and tidy the column types."""
    query = (
        "SELECT voyage_no, broker_ref, cancelled_flag, settlement_date, gross_amount, surveyor_ref "
        "FROM qnm.broker_voyage WHERE gross_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_voyage_period_2: %d rows', len(frame))
    return frame


def is_broker_voyage_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker voyage extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_voyage_delta_4(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the broker voyage rows for one gross amount and tidy the column types."""
    query = (
        "SELECT voyage_no, broker_ref, cancelled_flag, settlement_date, gross_amount, surveyor_ref "
        "FROM qnm.broker_voyage WHERE gross_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_voyage_delta_4: %d rows', len(frame))
    return frame


def is_broker_voyage_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker voyage enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



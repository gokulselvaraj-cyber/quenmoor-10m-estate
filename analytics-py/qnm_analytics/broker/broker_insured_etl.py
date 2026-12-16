"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_insured_delta(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the broker insured rows for one tax amount and tidy the column types."""
    query = (
        "SELECT insured_no, broker_ref, approved_flag, voyage_ref, remarks, created_ts "
        "FROM qnm.broker_insured WHERE tax_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_insured_delta: %d rows', len(frame))
    return frame


def load_broker_insured_daily(conn, insured_name: str) -> pd.DataFrame:
    """Read the broker insured rows for one insured name and tidy the column types."""
    query = (
        "SELECT insured_no, broker_ref, approved_flag, voyage_ref, remarks, created_ts "
        "FROM qnm.broker_insured WHERE insured_name = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_insured_daily: %d rows', len(frame))
    return frame


def load_broker_insured_daily_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the broker insured rows for one approved flag and tidy the column types."""
    query = (
        "SELECT insured_no, broker_ref, approved_flag, voyage_ref, remarks, created_ts "
        "FROM qnm.broker_insured WHERE approved_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_insured_daily_2: %d rows', len(frame))
    return frame


def load_broker_insured_delta_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the broker insured rows for one contact email and tidy the column types."""
    query = (
        "SELECT insured_no, broker_ref, approved_flag, voyage_ref, remarks, created_ts "
        "FROM qnm.broker_insured WHERE contact_email = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_insured_delta_2: %d rows', len(frame))
    return frame


def load_broker_insured_open(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the broker insured rows for one approved flag and tidy the column types."""
    query = (
        "SELECT insured_no, broker_ref, approved_flag, voyage_ref, remarks, created_ts "
        "FROM qnm.broker_insured WHERE approved_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_insured_open: %d rows', len(frame))
    return frame


def is_broker_insured_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker insured reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_insured_delta_3(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the broker insured rows for one tax amount and tidy the column types."""
    query = (
        "SELECT insured_no, broker_ref, approved_flag, voyage_ref, remarks, created_ts "
        "FROM qnm.broker_insured WHERE tax_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_insured_delta_3: %d rows', len(frame))
    return frame


def is_broker_insured_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker insured reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_insured_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker insured approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_insured_open_2(conn, created_by: str) -> pd.DataFrame:
    """Read the broker insured rows for one created by and tidy the column types."""
    query = (
        "SELECT insured_no, broker_ref, approved_flag, voyage_ref, remarks, created_ts "
        "FROM qnm.broker_insured WHERE created_by = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_insured_open_2: %d rows', len(frame))
    return frame


def load_broker_insured_delta_4(conn, created_by: str) -> pd.DataFrame:
    """Read the broker insured rows for one created by and tidy the column types."""
    query = (
        "SELECT insured_no, broker_ref, approved_flag, voyage_ref, remarks, created_ts "
        "FROM qnm.broker_insured WHERE created_by = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_insured_delta_4: %d rows', len(frame))
    return frame


def load_broker_insured_daily_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the broker insured rows for one insured name and tidy the column types."""
    query = (
        "SELECT insured_no, broker_ref, approved_flag, voyage_ref, remarks, created_ts "
        "FROM qnm.broker_insured WHERE insured_name = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_insured_daily_3: %d rows', len(frame))
    return frame


def load_broker_insured_delta_5(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the broker insured rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT insured_no, broker_ref, approved_flag, voyage_ref, remarks, created_ts "
        "FROM qnm.broker_insured WHERE voyage_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_insured_delta_5: %d rows', len(frame))
    return frame


def load_broker_insured_period(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the broker insured rows for one tax amount and tidy the column types."""
    query = (
        "SELECT insured_no, broker_ref, approved_flag, voyage_ref, remarks, created_ts "
        "FROM qnm.broker_insured WHERE tax_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_insured_period: %d rows', len(frame))
    return frame



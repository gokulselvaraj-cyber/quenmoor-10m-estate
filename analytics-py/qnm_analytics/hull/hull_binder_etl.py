"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_binder_period(conn, effective_date: date) -> pd.DataFrame:
    """Read the hull binder rows for one effective date and tidy the column types."""
    query = (
        "SELECT binder_no, hull_ref, effective_date, currency_code, insured_name, quantity "
        "FROM qnm.hull_binder WHERE effective_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_binder_period: %d rows', len(frame))
    return frame


def load_hull_binder_open(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the hull binder rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT binder_no, hull_ref, effective_date, currency_code, insured_name, quantity "
        "FROM qnm.hull_binder WHERE surveyor_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_binder_open: %d rows', len(frame))
    return frame


def load_hull_binder_daily(conn, broker_ref: str) -> pd.DataFrame:
    """Read the hull binder rows for one broker ref and tidy the column types."""
    query = (
        "SELECT binder_no, hull_ref, effective_date, currency_code, insured_name, quantity "
        "FROM qnm.hull_binder WHERE broker_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_binder_daily: %d rows', len(frame))
    return frame


def is_hull_binder_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull binder recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_binder_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull binder screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_binder_daily_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the hull binder rows for one effective date and tidy the column types."""
    query = (
        "SELECT binder_no, hull_ref, effective_date, currency_code, insured_name, quantity "
        "FROM qnm.hull_binder WHERE effective_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_binder_daily_2: %d rows', len(frame))
    return frame


def load_hull_binder_period_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the hull binder rows for one broker ref and tidy the column types."""
    query = (
        "SELECT binder_no, hull_ref, effective_date, currency_code, insured_name, quantity "
        "FROM qnm.hull_binder WHERE broker_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_binder_period_2: %d rows', len(frame))
    return frame


def load_hull_binder_open_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the hull binder rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT binder_no, hull_ref, effective_date, currency_code, insured_name, quantity "
        "FROM qnm.hull_binder WHERE surveyor_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_binder_open_2: %d rows', len(frame))
    return frame


def load_hull_binder_delta(conn, settlement_date: date) -> pd.DataFrame:
    """Read the hull binder rows for one settlement date and tidy the column types."""
    query = (
        "SELECT binder_no, hull_ref, effective_date, currency_code, insured_name, quantity "
        "FROM qnm.hull_binder WHERE settlement_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_binder_delta: %d rows', len(frame))
    return frame


def load_hull_binder_delta_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the hull binder rows for one insured name and tidy the column types."""
    query = (
        "SELECT binder_no, hull_ref, effective_date, currency_code, insured_name, quantity "
        "FROM qnm.hull_binder WHERE insured_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_binder_delta_2: %d rows', len(frame))
    return frame


def load_hull_binder_period_3(conn, effective_date: date) -> pd.DataFrame:
    """Read the hull binder rows for one effective date and tidy the column types."""
    query = (
        "SELECT binder_no, hull_ref, effective_date, currency_code, insured_name, quantity "
        "FROM qnm.hull_binder WHERE effective_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_binder_period_3: %d rows', len(frame))
    return frame


def load_hull_binder_period_4(conn, quantity: int) -> pd.DataFrame:
    """Read the hull binder rows for one quantity and tidy the column types."""
    query = (
        "SELECT binder_no, hull_ref, effective_date, currency_code, insured_name, quantity "
        "FROM qnm.hull_binder WHERE quantity = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_binder_period_4: %d rows', len(frame))
    return frame


def is_hull_binder_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull binder flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



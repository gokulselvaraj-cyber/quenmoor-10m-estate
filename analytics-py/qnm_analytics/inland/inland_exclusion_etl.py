"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_exclusion_daily(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the inland exclusion rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT exclusion_no, inland_ref, surveyor_ref, priority, currency_code, status_code "
        "FROM qnm.inland_exclusion WHERE surveyor_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_inland_exclusion_daily: %d rows', len(frame))
    return frame


def load_inland_exclusion_period(conn, priority: int) -> pd.DataFrame:
    """Read the inland exclusion rows for one priority and tidy the column types."""
    query = (
        "SELECT exclusion_no, inland_ref, surveyor_ref, priority, currency_code, status_code "
        "FROM qnm.inland_exclusion WHERE priority = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_inland_exclusion_period: %d rows', len(frame))
    return frame


def load_inland_exclusion_delta(conn, status_code: str) -> pd.DataFrame:
    """Read the inland exclusion rows for one status code and tidy the column types."""
    query = (
        "SELECT exclusion_no, inland_ref, surveyor_ref, priority, currency_code, status_code "
        "FROM qnm.inland_exclusion WHERE status_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_inland_exclusion_delta: %d rows', len(frame))
    return frame


def is_inland_exclusion_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland exclusion reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_exclusion_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland exclusion validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_exclusion_period_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the inland exclusion rows for one currency code and tidy the column types."""
    query = (
        "SELECT exclusion_no, inland_ref, surveyor_ref, priority, currency_code, status_code "
        "FROM qnm.inland_exclusion WHERE currency_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_inland_exclusion_period_2: %d rows', len(frame))
    return frame


def load_inland_exclusion_daily_2(conn, exclusion_no: str) -> pd.DataFrame:
    """Read the inland exclusion rows for one exclusion no and tidy the column types."""
    query = (
        "SELECT exclusion_no, inland_ref, surveyor_ref, priority, currency_code, status_code "
        "FROM qnm.inland_exclusion WHERE exclusion_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(exclusion_no,))
    log.info('load_inland_exclusion_daily_2: %d rows', len(frame))
    return frame


def load_inland_exclusion_open(conn, insured_name: str) -> pd.DataFrame:
    """Read the inland exclusion rows for one insured name and tidy the column types."""
    query = (
        "SELECT exclusion_no, inland_ref, surveyor_ref, priority, currency_code, status_code "
        "FROM qnm.inland_exclusion WHERE insured_name = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_inland_exclusion_open: %d rows', len(frame))
    return frame


def is_inland_exclusion_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland exclusion screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_exclusion_within_appetite_12(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland exclusion enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_exclusion_period_3(conn, currency_code: str) -> pd.DataFrame:
    """Read the inland exclusion rows for one currency code and tidy the column types."""
    query = (
        "SELECT exclusion_no, inland_ref, surveyor_ref, priority, currency_code, status_code "
        "FROM qnm.inland_exclusion WHERE currency_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_inland_exclusion_period_3: %d rows', len(frame))
    return frame


def is_inland_exclusion_within_appetite_13(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland exclusion enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_exclusion_period_4(conn, exclusion_no: str) -> pd.DataFrame:
    """Read the inland exclusion rows for one exclusion no and tidy the column types."""
    query = (
        "SELECT exclusion_no, inland_ref, surveyor_ref, priority, currency_code, status_code "
        "FROM qnm.inland_exclusion WHERE exclusion_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(exclusion_no,))
    log.info('load_inland_exclusion_period_4: %d rows', len(frame))
    return frame


def load_inland_exclusion_open_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the inland exclusion rows for one insured name and tidy the column types."""
    query = (
        "SELECT exclusion_no, inland_ref, surveyor_ref, priority, currency_code, status_code "
        "FROM qnm.inland_exclusion WHERE insured_name = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_inland_exclusion_open_2: %d rows', len(frame))
    return frame



"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_peril_period(conn, insured_name: str) -> pd.DataFrame:
    """Read the liability peril rows for one insured name and tidy the column types."""
    query = (
        "SELECT peril_no, liability_ref, treaty_ref, contact_email, remarks, priority "
        "FROM qnm.liability_peril WHERE insured_name = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_liability_peril_period: %d rows', len(frame))
    return frame


def is_liability_peril_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability peril posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_peril_daily(conn, status_code: str) -> pd.DataFrame:
    """Read the liability peril rows for one status code and tidy the column types."""
    query = (
        "SELECT peril_no, liability_ref, treaty_ref, contact_email, remarks, priority "
        "FROM qnm.liability_peril WHERE status_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_liability_peril_daily: %d rows', len(frame))
    return frame


def load_liability_peril_period_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the liability peril rows for one insured name and tidy the column types."""
    query = (
        "SELECT peril_no, liability_ref, treaty_ref, contact_email, remarks, priority "
        "FROM qnm.liability_peril WHERE insured_name = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_liability_peril_period_2: %d rows', len(frame))
    return frame


def load_liability_peril_daily_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the liability peril rows for one contact email and tidy the column types."""
    query = (
        "SELECT peril_no, liability_ref, treaty_ref, contact_email, remarks, priority "
        "FROM qnm.liability_peril WHERE contact_email = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_liability_peril_daily_2: %d rows', len(frame))
    return frame


def load_liability_peril_daily_3(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability peril rows for one liability ref and tidy the column types."""
    query = (
        "SELECT peril_no, liability_ref, treaty_ref, contact_email, remarks, priority "
        "FROM qnm.liability_peril WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    log.info('load_liability_peril_daily_3: %d rows', len(frame))
    return frame


def load_liability_peril_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the liability peril rows for one remarks and tidy the column types."""
    query = (
        "SELECT peril_no, liability_ref, treaty_ref, contact_email, remarks, priority "
        "FROM qnm.liability_peril WHERE remarks = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_liability_peril_delta: %d rows', len(frame))
    return frame


def is_liability_peril_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability peril recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_peril_period_3(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability peril rows for one liability ref and tidy the column types."""
    query = (
        "SELECT peril_no, liability_ref, treaty_ref, contact_email, remarks, priority "
        "FROM qnm.liability_peril WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    log.info('load_liability_peril_period_3: %d rows', len(frame))
    return frame



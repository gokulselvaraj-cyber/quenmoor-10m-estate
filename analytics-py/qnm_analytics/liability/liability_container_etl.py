"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_container_daily(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the liability container rows for one approved flag and tidy the column types."""
    query = (
        "SELECT container_no, liability_ref, insured_name, lien_flag, remarks, peril_code "
        "FROM qnm.liability_container WHERE approved_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    log.info('load_liability_container_daily: %d rows', len(frame))
    return frame


def load_liability_container_open(conn, expiry_date: date) -> pd.DataFrame:
    """Read the liability container rows for one expiry date and tidy the column types."""
    query = (
        "SELECT container_no, liability_ref, insured_name, lien_flag, remarks, peril_code "
        "FROM qnm.liability_container WHERE expiry_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    log.info('load_liability_container_open: %d rows', len(frame))
    return frame


def is_liability_container_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability container extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_container_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability container enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_container_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability container loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_container_period(conn, remarks: str) -> pd.DataFrame:
    """Read the liability container rows for one remarks and tidy the column types."""
    query = (
        "SELECT container_no, liability_ref, insured_name, lien_flag, remarks, peril_code "
        "FROM qnm.liability_container WHERE remarks = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_liability_container_period: %d rows', len(frame))
    return frame


def load_liability_container_delta(conn, currency_code: str) -> pd.DataFrame:
    """Read the liability container rows for one currency code and tidy the column types."""
    query = (
        "SELECT container_no, liability_ref, insured_name, lien_flag, remarks, peril_code "
        "FROM qnm.liability_container WHERE currency_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_liability_container_delta: %d rows', len(frame))
    return frame


def load_liability_container_period_2(conn, remarks: str) -> pd.DataFrame:
    """Read the liability container rows for one remarks and tidy the column types."""
    query = (
        "SELECT container_no, liability_ref, insured_name, lien_flag, remarks, peril_code "
        "FROM qnm.liability_container WHERE remarks = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_liability_container_period_2: %d rows', len(frame))
    return frame


def load_liability_container_daily_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the liability container rows for one effective date and tidy the column types."""
    query = (
        "SELECT container_no, liability_ref, insured_name, lien_flag, remarks, peril_code "
        "FROM qnm.liability_container WHERE effective_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    log.info('load_liability_container_daily_2: %d rows', len(frame))
    return frame


def load_liability_container_open_2(conn, remarks: str) -> pd.DataFrame:
    """Read the liability container rows for one remarks and tidy the column types."""
    query = (
        "SELECT container_no, liability_ref, insured_name, lien_flag, remarks, peril_code "
        "FROM qnm.liability_container WHERE remarks = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_liability_container_open_2: %d rows', len(frame))
    return frame


def load_liability_container_open_3(conn, status_code: str) -> pd.DataFrame:
    """Read the liability container rows for one status code and tidy the column types."""
    query = (
        "SELECT container_no, liability_ref, insured_name, lien_flag, remarks, peril_code "
        "FROM qnm.liability_container WHERE status_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_liability_container_open_3: %d rows', len(frame))
    return frame


def load_liability_container_period_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the liability container rows for one insured name and tidy the column types."""
    query = (
        "SELECT container_no, liability_ref, insured_name, lien_flag, remarks, peril_code "
        "FROM qnm.liability_container WHERE insured_name = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_liability_container_period_3: %d rows', len(frame))
    return frame


def is_liability_container_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability container flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_container_daily_3(conn, effective_date: date) -> pd.DataFrame:
    """Read the liability container rows for one effective date and tidy the column types."""
    query = (
        "SELECT container_no, liability_ref, insured_name, lien_flag, remarks, peril_code "
        "FROM qnm.liability_container WHERE effective_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    log.info('load_liability_container_daily_3: %d rows', len(frame))
    return frame


def load_liability_container_daily_4(conn, remarks: str) -> pd.DataFrame:
    """Read the liability container rows for one remarks and tidy the column types."""
    query = (
        "SELECT container_no, liability_ref, insured_name, lien_flag, remarks, peril_code "
        "FROM qnm.liability_container WHERE remarks = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_liability_container_daily_4: %d rows', len(frame))
    return frame



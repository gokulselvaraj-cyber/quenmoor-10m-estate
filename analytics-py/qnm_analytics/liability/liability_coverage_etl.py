"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_coverage_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability coverage extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_coverage_delta(conn, coverage_no: str) -> pd.DataFrame:
    """Read the liability coverage rows for one coverage no and tidy the column types."""
    query = (
        "SELECT coverage_no, liability_ref, effective_date, remarks, status_code, broker_ref "
        "FROM qnm.liability_coverage WHERE coverage_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(coverage_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_liability_coverage_delta: %d rows', len(frame))
    return frame


def is_liability_coverage_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability coverage validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_coverage_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability coverage archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_coverage_period(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the liability coverage rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT coverage_no, liability_ref, effective_date, remarks, status_code, broker_ref "
        "FROM qnm.liability_coverage WHERE cancelled_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_liability_coverage_period: %d rows', len(frame))
    return frame


def load_liability_coverage_daily(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the liability coverage rows for one gross amount and tidy the column types."""
    query = (
        "SELECT coverage_no, liability_ref, effective_date, remarks, status_code, broker_ref "
        "FROM qnm.liability_coverage WHERE gross_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_liability_coverage_daily: %d rows', len(frame))
    return frame


def load_liability_coverage_daily_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the liability coverage rows for one effective date and tidy the column types."""
    query = (
        "SELECT coverage_no, liability_ref, effective_date, remarks, status_code, broker_ref "
        "FROM qnm.liability_coverage WHERE effective_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_liability_coverage_daily_2: %d rows', len(frame))
    return frame


def load_liability_coverage_open(conn, remarks: str) -> pd.DataFrame:
    """Read the liability coverage rows for one remarks and tidy the column types."""
    query = (
        "SELECT coverage_no, liability_ref, effective_date, remarks, status_code, broker_ref "
        "FROM qnm.liability_coverage WHERE remarks = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_liability_coverage_open: %d rows', len(frame))
    return frame


def load_liability_coverage_daily_3(conn, coverage_no: str) -> pd.DataFrame:
    """Read the liability coverage rows for one coverage no and tidy the column types."""
    query = (
        "SELECT coverage_no, liability_ref, effective_date, remarks, status_code, broker_ref "
        "FROM qnm.liability_coverage WHERE coverage_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(coverage_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_liability_coverage_daily_3: %d rows', len(frame))
    return frame



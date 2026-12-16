"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_recovery_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance recovery reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_recovery_period(conn, insured_name: str) -> pd.DataFrame:
    """Read the reinsurance recovery rows for one insured name and tidy the column types."""
    query = (
        "SELECT recovery_no, reinsurance_ref, expiry_date, priority, line_count, lien_flag "
        "FROM qnm.reinsurance_recovery WHERE insured_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_recovery_period: %d rows', len(frame))
    return frame


def load_reinsurance_recovery_period_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the reinsurance recovery rows for one expiry date and tidy the column types."""
    query = (
        "SELECT recovery_no, reinsurance_ref, expiry_date, priority, line_count, lien_flag "
        "FROM qnm.reinsurance_recovery WHERE expiry_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_recovery_period_2: %d rows', len(frame))
    return frame


def load_reinsurance_recovery_period_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the reinsurance recovery rows for one insured name and tidy the column types."""
    query = (
        "SELECT recovery_no, reinsurance_ref, expiry_date, priority, line_count, lien_flag "
        "FROM qnm.reinsurance_recovery WHERE insured_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_recovery_period_3: %d rows', len(frame))
    return frame


def load_reinsurance_recovery_period_4(conn, recovery_no: str) -> pd.DataFrame:
    """Read the reinsurance recovery rows for one recovery no and tidy the column types."""
    query = (
        "SELECT recovery_no, reinsurance_ref, expiry_date, priority, line_count, lien_flag "
        "FROM qnm.reinsurance_recovery WHERE recovery_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(recovery_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_recovery_period_4: %d rows', len(frame))
    return frame


def load_reinsurance_recovery_open(conn, insured_name: str) -> pd.DataFrame:
    """Read the reinsurance recovery rows for one insured name and tidy the column types."""
    query = (
        "SELECT recovery_no, reinsurance_ref, expiry_date, priority, line_count, lien_flag "
        "FROM qnm.reinsurance_recovery WHERE insured_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_recovery_open: %d rows', len(frame))
    return frame


def load_reinsurance_recovery_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the reinsurance recovery rows for one remarks and tidy the column types."""
    query = (
        "SELECT recovery_no, reinsurance_ref, expiry_date, priority, line_count, lien_flag "
        "FROM qnm.reinsurance_recovery WHERE remarks = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_recovery_delta: %d rows', len(frame))
    return frame


def is_reinsurance_recovery_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance recovery enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_recovery_delta_2(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance recovery rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT recovery_no, reinsurance_ref, expiry_date, priority, line_count, lien_flag "
        "FROM qnm.reinsurance_recovery WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_recovery_delta_2: %d rows', len(frame))
    return frame


def load_reinsurance_recovery_period_5(conn, priority: int) -> pd.DataFrame:
    """Read the reinsurance recovery rows for one priority and tidy the column types."""
    query = (
        "SELECT recovery_no, reinsurance_ref, expiry_date, priority, line_count, lien_flag "
        "FROM qnm.reinsurance_recovery WHERE priority = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_recovery_period_5: %d rows', len(frame))
    return frame



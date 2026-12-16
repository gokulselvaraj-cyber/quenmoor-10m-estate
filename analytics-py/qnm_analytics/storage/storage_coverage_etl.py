"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_coverage_period(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the storage coverage rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT coverage_no, storage_ref, treaty_ref, voyage_ref, peril_code, quantity "
        "FROM qnm.storage_coverage WHERE deductible_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    log.info('load_storage_coverage_period: %d rows', len(frame))
    return frame


def load_storage_coverage_daily(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the storage coverage rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT coverage_no, storage_ref, treaty_ref, voyage_ref, peril_code, quantity "
        "FROM qnm.storage_coverage WHERE deductible_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    log.info('load_storage_coverage_daily: %d rows', len(frame))
    return frame


def load_storage_coverage_open(conn, coverage_no: str) -> pd.DataFrame:
    """Read the storage coverage rows for one coverage no and tidy the column types."""
    query = (
        "SELECT coverage_no, storage_ref, treaty_ref, voyage_ref, peril_code, quantity "
        "FROM qnm.storage_coverage WHERE coverage_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(coverage_no,))
    log.info('load_storage_coverage_open: %d rows', len(frame))
    return frame


def is_storage_coverage_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage coverage posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_coverage_daily_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the storage coverage rows for one net amount and tidy the column types."""
    query = (
        "SELECT coverage_no, storage_ref, treaty_ref, voyage_ref, peril_code, quantity "
        "FROM qnm.storage_coverage WHERE net_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    log.info('load_storage_coverage_daily_2: %d rows', len(frame))
    return frame


def load_storage_coverage_period_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the storage coverage rows for one peril code and tidy the column types."""
    query = (
        "SELECT coverage_no, storage_ref, treaty_ref, voyage_ref, peril_code, quantity "
        "FROM qnm.storage_coverage WHERE peril_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    log.info('load_storage_coverage_period_2: %d rows', len(frame))
    return frame


def load_storage_coverage_period_3(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the storage coverage rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT coverage_no, storage_ref, treaty_ref, voyage_ref, peril_code, quantity "
        "FROM qnm.storage_coverage WHERE treaty_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_storage_coverage_period_3: %d rows', len(frame))
    return frame


def is_storage_coverage_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage coverage screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_coverage_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage coverage validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_coverage_open_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the storage coverage rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT coverage_no, storage_ref, treaty_ref, voyage_ref, peril_code, quantity "
        "FROM qnm.storage_coverage WHERE voyage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_storage_coverage_open_2: %d rows', len(frame))
    return frame


def is_storage_coverage_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage coverage approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_coverage_open_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the storage coverage rows for one contact email and tidy the column types."""
    query = (
        "SELECT coverage_no, storage_ref, treaty_ref, voyage_ref, peril_code, quantity "
        "FROM qnm.storage_coverage WHERE contact_email = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_storage_coverage_open_3: %d rows', len(frame))
    return frame


def load_storage_coverage_open_4(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the storage coverage rows for one lien flag and tidy the column types."""
    query = (
        "SELECT coverage_no, storage_ref, treaty_ref, voyage_ref, peril_code, quantity "
        "FROM qnm.storage_coverage WHERE lien_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_storage_coverage_open_4: %d rows', len(frame))
    return frame



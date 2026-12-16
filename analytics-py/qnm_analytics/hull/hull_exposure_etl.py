"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_hull_exposure_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull exposure screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_exposure_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull exposure allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_exposure_delta(conn, exposure_no: str) -> pd.DataFrame:
    """Read the hull exposure rows for one exposure no and tidy the column types."""
    query = (
        "SELECT exposure_no, hull_ref, gross_amount, line_count, vessel_name, created_by "
        "FROM qnm.hull_exposure WHERE exposure_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(exposure_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_exposure_delta: %d rows', len(frame))
    return frame


def is_hull_exposure_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull exposure validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_exposure_open(conn, status_code: str) -> pd.DataFrame:
    """Read the hull exposure rows for one status code and tidy the column types."""
    query = (
        "SELECT exposure_no, hull_ref, gross_amount, line_count, vessel_name, created_by "
        "FROM qnm.hull_exposure WHERE status_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_exposure_open: %d rows', len(frame))
    return frame


def load_hull_exposure_daily(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the hull exposure rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT exposure_no, hull_ref, gross_amount, line_count, vessel_name, created_by "
        "FROM qnm.hull_exposure WHERE reserve_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_exposure_daily: %d rows', len(frame))
    return frame


def is_hull_exposure_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull exposure validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_exposure_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull exposure archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_exposure_period(conn, created_by: str) -> pd.DataFrame:
    """Read the hull exposure rows for one created by and tidy the column types."""
    query = (
        "SELECT exposure_no, hull_ref, gross_amount, line_count, vessel_name, created_by "
        "FROM qnm.hull_exposure WHERE created_by = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_exposure_period: %d rows', len(frame))
    return frame


def is_hull_exposure_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull exposure enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_exposure_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull exposure posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_exposure_period_2(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull exposure rows for one hull ref and tidy the column types."""
    query = (
        "SELECT exposure_no, hull_ref, gross_amount, line_count, vessel_name, created_by "
        "FROM qnm.hull_exposure WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_exposure_period_2: %d rows', len(frame))
    return frame


def load_hull_exposure_period_3(conn, status_code: str) -> pd.DataFrame:
    """Read the hull exposure rows for one status code and tidy the column types."""
    query = (
        "SELECT exposure_no, hull_ref, gross_amount, line_count, vessel_name, created_by "
        "FROM qnm.hull_exposure WHERE status_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_exposure_period_3: %d rows', len(frame))
    return frame



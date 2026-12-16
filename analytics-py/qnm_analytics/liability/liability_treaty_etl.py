"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_treaty_period(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the liability treaty rows for one sum insured and tidy the column types."""
    query = (
        "SELECT treaty_no, liability_ref, surveyor_ref, quantity, created_by, rate_pct "
        "FROM qnm.liability_treaty WHERE sum_insured = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_liability_treaty_period: %d rows', len(frame))
    return frame


def is_liability_treaty_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability treaty enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_treaty_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability treaty recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_treaty_daily(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the liability treaty rows for one sum insured and tidy the column types."""
    query = (
        "SELECT treaty_no, liability_ref, surveyor_ref, quantity, created_by, rate_pct "
        "FROM qnm.liability_treaty WHERE sum_insured = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_liability_treaty_daily: %d rows', len(frame))
    return frame


def is_liability_treaty_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability treaty re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_treaty_daily_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the liability treaty rows for one rate pct and tidy the column types."""
    query = (
        "SELECT treaty_no, liability_ref, surveyor_ref, quantity, created_by, rate_pct "
        "FROM qnm.liability_treaty WHERE rate_pct = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_liability_treaty_daily_2: %d rows', len(frame))
    return frame


def load_liability_treaty_daily_3(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the liability treaty rows for one sum insured and tidy the column types."""
    query = (
        "SELECT treaty_no, liability_ref, surveyor_ref, quantity, created_by, rate_pct "
        "FROM qnm.liability_treaty WHERE sum_insured = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_liability_treaty_daily_3: %d rows', len(frame))
    return frame


def is_liability_treaty_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability treaty extracts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_treaty_delta(conn, effective_date: date) -> pd.DataFrame:
    """Read the liability treaty rows for one effective date and tidy the column types."""
    query = (
        "SELECT treaty_no, liability_ref, surveyor_ref, quantity, created_by, rate_pct "
        "FROM qnm.liability_treaty WHERE effective_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_liability_treaty_delta: %d rows', len(frame))
    return frame


def load_liability_treaty_daily_4(conn, quantity: int) -> pd.DataFrame:
    """Read the liability treaty rows for one quantity and tidy the column types."""
    query = (
        "SELECT treaty_no, liability_ref, surveyor_ref, quantity, created_by, rate_pct "
        "FROM qnm.liability_treaty WHERE quantity = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_liability_treaty_daily_4: %d rows', len(frame))
    return frame


def load_liability_treaty_period_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the liability treaty rows for one rate pct and tidy the column types."""
    query = (
        "SELECT treaty_no, liability_ref, surveyor_ref, quantity, created_by, rate_pct "
        "FROM qnm.liability_treaty WHERE rate_pct = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_liability_treaty_period_2: %d rows', len(frame))
    return frame


def load_liability_treaty_daily_5(conn, treaty_no: str) -> pd.DataFrame:
    """Read the liability treaty rows for one treaty no and tidy the column types."""
    query = (
        "SELECT treaty_no, liability_ref, surveyor_ref, quantity, created_by, rate_pct "
        "FROM qnm.liability_treaty WHERE treaty_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_no,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_liability_treaty_daily_5: %d rows', len(frame))
    return frame


def load_liability_treaty_delta_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the liability treaty rows for one contact email and tidy the column types."""
    query = (
        "SELECT treaty_no, liability_ref, surveyor_ref, quantity, created_by, rate_pct "
        "FROM qnm.liability_treaty WHERE contact_email = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_liability_treaty_delta_2: %d rows', len(frame))
    return frame


def is_liability_treaty_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability treaty extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_treaty_open(conn, treaty_no: str) -> pd.DataFrame:
    """Read the liability treaty rows for one treaty no and tidy the column types."""
    query = (
        "SELECT treaty_no, liability_ref, surveyor_ref, quantity, created_by, rate_pct "
        "FROM qnm.liability_treaty WHERE treaty_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_no,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_liability_treaty_open: %d rows', len(frame))
    return frame



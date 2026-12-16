"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_certificate_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability certificate validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_certificate_period(conn, broker_ref: str) -> pd.DataFrame:
    """Read the liability certificate rows for one broker ref and tidy the column types."""
    query = (
        "SELECT certificate_no, liability_ref, status_code, deductible_amount, treaty_ref, broker_ref "
        "FROM qnm.liability_certificate WHERE broker_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_certificate_period: %d rows', len(frame))
    return frame


def is_liability_certificate_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability certificate extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_certificate_daily(conn, status_code: str) -> pd.DataFrame:
    """Read the liability certificate rows for one status code and tidy the column types."""
    query = (
        "SELECT certificate_no, liability_ref, status_code, deductible_amount, treaty_ref, broker_ref "
        "FROM qnm.liability_certificate WHERE status_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_certificate_daily: %d rows', len(frame))
    return frame


def load_liability_certificate_period_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the liability certificate rows for one vessel name and tidy the column types."""
    query = (
        "SELECT certificate_no, liability_ref, status_code, deductible_amount, treaty_ref, broker_ref "
        "FROM qnm.liability_certificate WHERE vessel_name = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_certificate_period_2: %d rows', len(frame))
    return frame


def load_liability_certificate_period_3(conn, status_code: str) -> pd.DataFrame:
    """Read the liability certificate rows for one status code and tidy the column types."""
    query = (
        "SELECT certificate_no, liability_ref, status_code, deductible_amount, treaty_ref, broker_ref "
        "FROM qnm.liability_certificate WHERE status_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_certificate_period_3: %d rows', len(frame))
    return frame


def load_liability_certificate_delta(conn, effective_date: date) -> pd.DataFrame:
    """Read the liability certificate rows for one effective date and tidy the column types."""
    query = (
        "SELECT certificate_no, liability_ref, status_code, deductible_amount, treaty_ref, broker_ref "
        "FROM qnm.liability_certificate WHERE effective_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_certificate_delta: %d rows', len(frame))
    return frame


def is_liability_certificate_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability certificate allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_certificate_delta_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the liability certificate rows for one effective date and tidy the column types."""
    query = (
        "SELECT certificate_no, liability_ref, status_code, deductible_amount, treaty_ref, broker_ref "
        "FROM qnm.liability_certificate WHERE effective_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_certificate_delta_2: %d rows', len(frame))
    return frame


def is_liability_certificate_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability certificate reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



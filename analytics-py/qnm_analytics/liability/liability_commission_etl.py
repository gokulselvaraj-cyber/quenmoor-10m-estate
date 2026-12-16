"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_commission_daily(conn, insured_name: str) -> pd.DataFrame:
    """Read the liability commission rows for one insured name and tidy the column types."""
    query = (
        "SELECT commission_no, liability_ref, reserve_amount, contact_email, surveyor_ref, insured_name "
        "FROM qnm.liability_commission WHERE insured_name = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_commission_daily: %d rows', len(frame))
    return frame


def is_liability_commission_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability commission loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_commission_delta(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability commission rows for one liability ref and tidy the column types."""
    query = (
        "SELECT commission_no, liability_ref, reserve_amount, contact_email, surveyor_ref, insured_name "
        "FROM qnm.liability_commission WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_commission_delta: %d rows', len(frame))
    return frame


def is_liability_commission_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability commission validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_commission_period(conn, priority: int) -> pd.DataFrame:
    """Read the liability commission rows for one priority and tidy the column types."""
    query = (
        "SELECT commission_no, liability_ref, reserve_amount, contact_email, surveyor_ref, insured_name "
        "FROM qnm.liability_commission WHERE priority = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_commission_period: %d rows', len(frame))
    return frame


def is_liability_commission_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability commission screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_commission_period_2(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability commission rows for one liability ref and tidy the column types."""
    query = (
        "SELECT commission_no, liability_ref, reserve_amount, contact_email, surveyor_ref, insured_name "
        "FROM qnm.liability_commission WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_commission_period_2: %d rows', len(frame))
    return frame


def load_liability_commission_daily_2(conn, created_by: str) -> pd.DataFrame:
    """Read the liability commission rows for one created by and tidy the column types."""
    query = (
        "SELECT commission_no, liability_ref, reserve_amount, contact_email, surveyor_ref, insured_name "
        "FROM qnm.liability_commission WHERE created_by = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_commission_daily_2: %d rows', len(frame))
    return frame


def load_liability_commission_open(conn, status_code: str) -> pd.DataFrame:
    """Read the liability commission rows for one status code and tidy the column types."""
    query = (
        "SELECT commission_no, liability_ref, reserve_amount, contact_email, surveyor_ref, insured_name "
        "FROM qnm.liability_commission WHERE status_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_commission_open: %d rows', len(frame))
    return frame



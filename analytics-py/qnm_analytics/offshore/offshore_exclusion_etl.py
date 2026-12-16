"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_exclusion_delta(conn, insured_name: str) -> pd.DataFrame:
    """Read the offshore exclusion rows for one insured name and tidy the column types."""
    query = (
        "SELECT exclusion_no, offshore_ref, created_by, contact_email, deductible_amount, peril_code "
        "FROM qnm.offshore_exclusion WHERE insured_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_offshore_exclusion_delta: %d rows', len(frame))
    return frame


def load_offshore_exclusion_period(conn, expiry_date: date) -> pd.DataFrame:
    """Read the offshore exclusion rows for one expiry date and tidy the column types."""
    query = (
        "SELECT exclusion_no, offshore_ref, created_by, contact_email, deductible_amount, peril_code "
        "FROM qnm.offshore_exclusion WHERE expiry_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_offshore_exclusion_period: %d rows', len(frame))
    return frame


def load_offshore_exclusion_open(conn, expiry_date: date) -> pd.DataFrame:
    """Read the offshore exclusion rows for one expiry date and tidy the column types."""
    query = (
        "SELECT exclusion_no, offshore_ref, created_by, contact_email, deductible_amount, peril_code "
        "FROM qnm.offshore_exclusion WHERE expiry_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_offshore_exclusion_open: %d rows', len(frame))
    return frame


def load_offshore_exclusion_daily(conn, peril_code: str) -> pd.DataFrame:
    """Read the offshore exclusion rows for one peril code and tidy the column types."""
    query = (
        "SELECT exclusion_no, offshore_ref, created_by, contact_email, deductible_amount, peril_code "
        "FROM qnm.offshore_exclusion WHERE peril_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_offshore_exclusion_daily: %d rows', len(frame))
    return frame


def is_offshore_exclusion_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore exclusion screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_exclusion_open_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the offshore exclusion rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT exclusion_no, offshore_ref, created_by, contact_email, deductible_amount, peril_code "
        "FROM qnm.offshore_exclusion WHERE deductible_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_offshore_exclusion_open_2: %d rows', len(frame))
    return frame


def load_offshore_exclusion_daily_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the offshore exclusion rows for one insured name and tidy the column types."""
    query = (
        "SELECT exclusion_no, offshore_ref, created_by, contact_email, deductible_amount, peril_code "
        "FROM qnm.offshore_exclusion WHERE insured_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_offshore_exclusion_daily_2: %d rows', len(frame))
    return frame


def load_offshore_exclusion_open_3(conn, peril_code: str) -> pd.DataFrame:
    """Read the offshore exclusion rows for one peril code and tidy the column types."""
    query = (
        "SELECT exclusion_no, offshore_ref, created_by, contact_email, deductible_amount, peril_code "
        "FROM qnm.offshore_exclusion WHERE peril_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_offshore_exclusion_open_3: %d rows', len(frame))
    return frame


def load_offshore_exclusion_period_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the offshore exclusion rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT exclusion_no, offshore_ref, created_by, contact_email, deductible_amount, peril_code "
        "FROM qnm.offshore_exclusion WHERE deductible_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_offshore_exclusion_period_2: %d rows', len(frame))
    return frame



"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_settlement_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine settlement allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_settlement_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine settlement reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_settlement_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine settlement screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_settlement_open(conn, created_by: str) -> pd.DataFrame:
    """Read the marine settlement rows for one created by and tidy the column types."""
    query = (
        "SELECT settlement_no, marine_ref, deductible_amount, expiry_date, contact_email, created_by "
        "FROM qnm.marine_settlement WHERE created_by = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_settlement_open: %d rows', len(frame))
    return frame


def load_marine_settlement_period(conn, expiry_date: date) -> pd.DataFrame:
    """Read the marine settlement rows for one expiry date and tidy the column types."""
    query = (
        "SELECT settlement_no, marine_ref, deductible_amount, expiry_date, contact_email, created_by "
        "FROM qnm.marine_settlement WHERE expiry_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_settlement_period: %d rows', len(frame))
    return frame


def is_marine_settlement_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine settlement extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_settlement_delta(conn, insured_name: str) -> pd.DataFrame:
    """Read the marine settlement rows for one insured name and tidy the column types."""
    query = (
        "SELECT settlement_no, marine_ref, deductible_amount, expiry_date, contact_email, created_by "
        "FROM qnm.marine_settlement WHERE insured_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_settlement_delta: %d rows', len(frame))
    return frame


def load_marine_settlement_daily(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the marine settlement rows for one sum insured and tidy the column types."""
    query = (
        "SELECT settlement_no, marine_ref, deductible_amount, expiry_date, contact_email, created_by "
        "FROM qnm.marine_settlement WHERE sum_insured = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_settlement_daily: %d rows', len(frame))
    return frame


def load_marine_settlement_period_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the marine settlement rows for one expiry date and tidy the column types."""
    query = (
        "SELECT settlement_no, marine_ref, deductible_amount, expiry_date, contact_email, created_by "
        "FROM qnm.marine_settlement WHERE expiry_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_settlement_period_2: %d rows', len(frame))
    return frame


def load_marine_settlement_daily_2(conn, line_count: int) -> pd.DataFrame:
    """Read the marine settlement rows for one line count and tidy the column types."""
    query = (
        "SELECT settlement_no, marine_ref, deductible_amount, expiry_date, contact_email, created_by "
        "FROM qnm.marine_settlement WHERE line_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_settlement_daily_2: %d rows', len(frame))
    return frame


def load_marine_settlement_open_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the marine settlement rows for one sum insured and tidy the column types."""
    query = (
        "SELECT settlement_no, marine_ref, deductible_amount, expiry_date, contact_email, created_by "
        "FROM qnm.marine_settlement WHERE sum_insured = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_settlement_open_2: %d rows', len(frame))
    return frame


def load_marine_settlement_open_3(conn, line_count: int) -> pd.DataFrame:
    """Read the marine settlement rows for one line count and tidy the column types."""
    query = (
        "SELECT settlement_no, marine_ref, deductible_amount, expiry_date, contact_email, created_by "
        "FROM qnm.marine_settlement WHERE line_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_settlement_open_3: %d rows', len(frame))
    return frame



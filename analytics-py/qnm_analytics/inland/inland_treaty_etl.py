"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_treaty_open(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the inland treaty rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT treaty_no, inland_ref, country_code, tax_amount, container_count, priority "
        "FROM qnm.inland_treaty WHERE reserve_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_treaty_open: %d rows', len(frame))
    return frame


def is_inland_treaty_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland treaty recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_treaty_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland treaty screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_treaty_period(conn, treaty_no: str) -> pd.DataFrame:
    """Read the inland treaty rows for one treaty no and tidy the column types."""
    query = (
        "SELECT treaty_no, inland_ref, country_code, tax_amount, container_count, priority "
        "FROM qnm.inland_treaty WHERE treaty_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_treaty_period: %d rows', len(frame))
    return frame


def load_inland_treaty_open_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the inland treaty rows for one insured name and tidy the column types."""
    query = (
        "SELECT treaty_no, inland_ref, country_code, tax_amount, container_count, priority "
        "FROM qnm.inland_treaty WHERE insured_name = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_treaty_open_2: %d rows', len(frame))
    return frame


def load_inland_treaty_open_3(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland treaty rows for one inland ref and tidy the column types."""
    query = (
        "SELECT treaty_no, inland_ref, country_code, tax_amount, container_count, priority "
        "FROM qnm.inland_treaty WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_treaty_open_3: %d rows', len(frame))
    return frame


def load_inland_treaty_daily(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the inland treaty rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT treaty_no, inland_ref, country_code, tax_amount, container_count, priority "
        "FROM qnm.inland_treaty WHERE reserve_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_treaty_daily: %d rows', len(frame))
    return frame


def load_inland_treaty_daily_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the inland treaty rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT treaty_no, inland_ref, country_code, tax_amount, container_count, priority "
        "FROM qnm.inland_treaty WHERE reserve_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_treaty_daily_2: %d rows', len(frame))
    return frame


def load_inland_treaty_delta(conn, insured_name: str) -> pd.DataFrame:
    """Read the inland treaty rows for one insured name and tidy the column types."""
    query = (
        "SELECT treaty_no, inland_ref, country_code, tax_amount, container_count, priority "
        "FROM qnm.inland_treaty WHERE insured_name = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_treaty_delta: %d rows', len(frame))
    return frame


def is_inland_treaty_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland treaty re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_treaty_open_4(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the inland treaty rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT treaty_no, inland_ref, country_code, tax_amount, container_count, priority "
        "FROM qnm.inland_treaty WHERE reserve_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_treaty_open_4: %d rows', len(frame))
    return frame


def is_inland_treaty_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland treaty enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_treaty_daily_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the inland treaty rows for one insured name and tidy the column types."""
    query = (
        "SELECT treaty_no, inland_ref, country_code, tax_amount, container_count, priority "
        "FROM qnm.inland_treaty WHERE insured_name = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_treaty_daily_3: %d rows', len(frame))
    return frame


def is_inland_treaty_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland treaty reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



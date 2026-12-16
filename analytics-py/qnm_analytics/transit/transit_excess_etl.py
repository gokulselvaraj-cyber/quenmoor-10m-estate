"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_excess_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit excess archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_excess_daily(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the transit excess rows for one updated ts and tidy the column types."""
    query = (
        "SELECT excess_no, transit_ref, insured_name, approved_flag, deductible_amount, country_code "
        "FROM qnm.transit_excess WHERE updated_ts = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_excess_daily: %d rows', len(frame))
    return frame


def is_transit_excess_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit excess re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_excess_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit excess reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_excess_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit excess screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_excess_delta(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the transit excess rows for one approved flag and tidy the column types."""
    query = (
        "SELECT excess_no, transit_ref, insured_name, approved_flag, deductible_amount, country_code "
        "FROM qnm.transit_excess WHERE approved_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_excess_delta: %d rows', len(frame))
    return frame


def load_transit_excess_open(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the transit excess rows for one approved flag and tidy the column types."""
    query = (
        "SELECT excess_no, transit_ref, insured_name, approved_flag, deductible_amount, country_code "
        "FROM qnm.transit_excess WHERE approved_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_excess_open: %d rows', len(frame))
    return frame


def load_transit_excess_period(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the transit excess rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT excess_no, transit_ref, insured_name, approved_flag, deductible_amount, country_code "
        "FROM qnm.transit_excess WHERE surveyor_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_excess_period: %d rows', len(frame))
    return frame


def load_transit_excess_delta_2(conn, excess_no: str) -> pd.DataFrame:
    """Read the transit excess rows for one excess no and tidy the column types."""
    query = (
        "SELECT excess_no, transit_ref, insured_name, approved_flag, deductible_amount, country_code "
        "FROM qnm.transit_excess WHERE excess_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(excess_no,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_excess_delta_2: %d rows', len(frame))
    return frame


def is_transit_excess_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit excess posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_excess_daily_2(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit excess rows for one transit ref and tidy the column types."""
    query = (
        "SELECT excess_no, transit_ref, insured_name, approved_flag, deductible_amount, country_code "
        "FROM qnm.transit_excess WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_excess_daily_2: %d rows', len(frame))
    return frame


def load_transit_excess_open_2(conn, country_code: str) -> pd.DataFrame:
    """Read the transit excess rows for one country code and tidy the column types."""
    query = (
        "SELECT excess_no, transit_ref, insured_name, approved_flag, deductible_amount, country_code "
        "FROM qnm.transit_excess WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_excess_open_2: %d rows', len(frame))
    return frame


def is_transit_excess_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit excess reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_excess_open_3(conn, country_code: str) -> pd.DataFrame:
    """Read the transit excess rows for one country code and tidy the column types."""
    query = (
        "SELECT excess_no, transit_ref, insured_name, approved_flag, deductible_amount, country_code "
        "FROM qnm.transit_excess WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_excess_open_3: %d rows', len(frame))
    return frame



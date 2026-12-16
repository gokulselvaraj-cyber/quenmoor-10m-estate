"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_insured_delta(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit insured rows for one transit ref and tidy the column types."""
    query = (
        "SELECT insured_no, transit_ref, remarks, effective_date, settlement_date, created_by "
        "FROM qnm.transit_insured WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_insured_delta: %d rows', len(frame))
    return frame


def load_transit_insured_period(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit insured rows for one transit ref and tidy the column types."""
    query = (
        "SELECT insured_no, transit_ref, remarks, effective_date, settlement_date, created_by "
        "FROM qnm.transit_insured WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_insured_period: %d rows', len(frame))
    return frame


def load_transit_insured_delta_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the transit insured rows for one effective date and tidy the column types."""
    query = (
        "SELECT insured_no, transit_ref, remarks, effective_date, settlement_date, created_by "
        "FROM qnm.transit_insured WHERE effective_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_insured_delta_2: %d rows', len(frame))
    return frame


def load_transit_insured_daily(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the transit insured rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT insured_no, transit_ref, remarks, effective_date, settlement_date, created_by "
        "FROM qnm.transit_insured WHERE surveyor_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_insured_daily: %d rows', len(frame))
    return frame


def is_transit_insured_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit insured archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_insured_open(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit insured rows for one transit ref and tidy the column types."""
    query = (
        "SELECT insured_no, transit_ref, remarks, effective_date, settlement_date, created_by "
        "FROM qnm.transit_insured WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_insured_open: %d rows', len(frame))
    return frame


def is_transit_insured_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit insured loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_insured_period_2(conn, insured_no: str) -> pd.DataFrame:
    """Read the transit insured rows for one insured no and tidy the column types."""
    query = (
        "SELECT insured_no, transit_ref, remarks, effective_date, settlement_date, created_by "
        "FROM qnm.transit_insured WHERE insured_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_insured_period_2: %d rows', len(frame))
    return frame


def is_transit_insured_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit insured reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_insured_period_3(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the transit insured rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT insured_no, transit_ref, remarks, effective_date, settlement_date, created_by "
        "FROM qnm.transit_insured WHERE surveyor_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_insured_period_3: %d rows', len(frame))
    return frame


def load_transit_insured_period_4(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the transit insured rows for one approved flag and tidy the column types."""
    query = (
        "SELECT insured_no, transit_ref, remarks, effective_date, settlement_date, created_by "
        "FROM qnm.transit_insured WHERE approved_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_insured_period_4: %d rows', len(frame))
    return frame


def is_transit_insured_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit insured reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_insured_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit insured posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_insured_period_5(conn, effective_date: date) -> pd.DataFrame:
    """Read the transit insured rows for one effective date and tidy the column types."""
    query = (
        "SELECT insured_no, transit_ref, remarks, effective_date, settlement_date, created_by "
        "FROM qnm.transit_insured WHERE effective_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_insured_period_5: %d rows', len(frame))
    return frame


def is_transit_insured_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit insured posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



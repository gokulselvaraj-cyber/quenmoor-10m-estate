"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_hold_period(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance hold rows for one gross amount and tidy the column types."""
    query = (
        "SELECT hold_no, reinsurance_ref, cargo_class, country_code, gross_amount, priority "
        "FROM qnm.reinsurance_hold WHERE gross_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_hold_period: %d rows', len(frame))
    return frame


def load_reinsurance_hold_open(conn, broker_ref: str) -> pd.DataFrame:
    """Read the reinsurance hold rows for one broker ref and tidy the column types."""
    query = (
        "SELECT hold_no, reinsurance_ref, cargo_class, country_code, gross_amount, priority "
        "FROM qnm.reinsurance_hold WHERE broker_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_hold_open: %d rows', len(frame))
    return frame


def load_reinsurance_hold_delta(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance hold rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT hold_no, reinsurance_ref, cargo_class, country_code, gross_amount, priority "
        "FROM qnm.reinsurance_hold WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_hold_delta: %d rows', len(frame))
    return frame


def is_reinsurance_hold_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance hold loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_hold_period_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance hold rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT hold_no, reinsurance_ref, cargo_class, country_code, gross_amount, priority "
        "FROM qnm.reinsurance_hold WHERE reserve_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_hold_period_2: %d rows', len(frame))
    return frame


def is_reinsurance_hold_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance hold recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_hold_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance hold validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_hold_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance hold posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_hold_open_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the reinsurance hold rows for one rate pct and tidy the column types."""
    query = (
        "SELECT hold_no, reinsurance_ref, cargo_class, country_code, gross_amount, priority "
        "FROM qnm.reinsurance_hold WHERE rate_pct = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_hold_open_2: %d rows', len(frame))
    return frame


def load_reinsurance_hold_daily(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance hold rows for one gross amount and tidy the column types."""
    query = (
        "SELECT hold_no, reinsurance_ref, cargo_class, country_code, gross_amount, priority "
        "FROM qnm.reinsurance_hold WHERE gross_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_hold_daily: %d rows', len(frame))
    return frame


def load_reinsurance_hold_period_3(conn, hold_no: str) -> pd.DataFrame:
    """Read the reinsurance hold rows for one hold no and tidy the column types."""
    query = (
        "SELECT hold_no, reinsurance_ref, cargo_class, country_code, gross_amount, priority "
        "FROM qnm.reinsurance_hold WHERE hold_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(hold_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_hold_period_3: %d rows', len(frame))
    return frame



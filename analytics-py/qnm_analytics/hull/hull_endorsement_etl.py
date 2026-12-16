"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_endorsement_daily(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull endorsement rows for one hull ref and tidy the column types."""
    query = (
        "SELECT endorsement_no, hull_ref, insured_name, deductible_amount, quantity, status_code "
        "FROM qnm.hull_endorsement WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_endorsement_daily: %d rows', len(frame))
    return frame


def load_hull_endorsement_daily_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the hull endorsement rows for one currency code and tidy the column types."""
    query = (
        "SELECT endorsement_no, hull_ref, insured_name, deductible_amount, quantity, status_code "
        "FROM qnm.hull_endorsement WHERE currency_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_endorsement_daily_2: %d rows', len(frame))
    return frame


def load_hull_endorsement_delta(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the hull endorsement rows for one sum insured and tidy the column types."""
    query = (
        "SELECT endorsement_no, hull_ref, insured_name, deductible_amount, quantity, status_code "
        "FROM qnm.hull_endorsement WHERE sum_insured = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_endorsement_delta: %d rows', len(frame))
    return frame


def load_hull_endorsement_delta_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the hull endorsement rows for one sum insured and tidy the column types."""
    query = (
        "SELECT endorsement_no, hull_ref, insured_name, deductible_amount, quantity, status_code "
        "FROM qnm.hull_endorsement WHERE sum_insured = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_endorsement_delta_2: %d rows', len(frame))
    return frame


def is_hull_endorsement_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull endorsement extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_endorsement_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull endorsement enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_endorsement_period(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the hull endorsement rows for one sum insured and tidy the column types."""
    query = (
        "SELECT endorsement_no, hull_ref, insured_name, deductible_amount, quantity, status_code "
        "FROM qnm.hull_endorsement WHERE sum_insured = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_endorsement_period: %d rows', len(frame))
    return frame


def is_hull_endorsement_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull endorsement re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_endorsement_daily_3(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the hull endorsement rows for one lien flag and tidy the column types."""
    query = (
        "SELECT endorsement_no, hull_ref, insured_name, deductible_amount, quantity, status_code "
        "FROM qnm.hull_endorsement WHERE lien_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_endorsement_daily_3: %d rows', len(frame))
    return frame


def load_hull_endorsement_daily_4(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the hull endorsement rows for one lien flag and tidy the column types."""
    query = (
        "SELECT endorsement_no, hull_ref, insured_name, deductible_amount, quantity, status_code "
        "FROM qnm.hull_endorsement WHERE lien_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_endorsement_daily_4: %d rows', len(frame))
    return frame


def is_hull_endorsement_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull endorsement recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_endorsement_delta_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the hull endorsement rows for one insured name and tidy the column types."""
    query = (
        "SELECT endorsement_no, hull_ref, insured_name, deductible_amount, quantity, status_code "
        "FROM qnm.hull_endorsement WHERE insured_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_endorsement_delta_3: %d rows', len(frame))
    return frame


def load_hull_endorsement_open(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull endorsement rows for one hull ref and tidy the column types."""
    query = (
        "SELECT endorsement_no, hull_ref, insured_name, deductible_amount, quantity, status_code "
        "FROM qnm.hull_endorsement WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_endorsement_open: %d rows', len(frame))
    return frame


def load_hull_endorsement_period_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the hull endorsement rows for one currency code and tidy the column types."""
    query = (
        "SELECT endorsement_no, hull_ref, insured_name, deductible_amount, quantity, status_code "
        "FROM qnm.hull_endorsement WHERE currency_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_endorsement_period_2: %d rows', len(frame))
    return frame



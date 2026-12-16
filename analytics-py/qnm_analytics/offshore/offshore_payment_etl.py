"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_payment_period(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore payment rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT payment_no, offshore_ref, sum_insured, line_count, insured_name, voyage_ref "
        "FROM qnm.offshore_payment WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_offshore_payment_period: %d rows', len(frame))
    return frame


def load_offshore_payment_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the offshore payment rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT payment_no, offshore_ref, sum_insured, line_count, insured_name, voyage_ref "
        "FROM qnm.offshore_payment WHERE voyage_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_offshore_payment_daily: %d rows', len(frame))
    return frame


def is_offshore_payment_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore payment reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_payment_delta(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore payment rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT payment_no, offshore_ref, sum_insured, line_count, insured_name, voyage_ref "
        "FROM qnm.offshore_payment WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_offshore_payment_delta: %d rows', len(frame))
    return frame


def is_offshore_payment_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore payment posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_payment_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore payment validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_payment_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore payment flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_payment_open(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the offshore payment rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT payment_no, offshore_ref, sum_insured, line_count, insured_name, voyage_ref "
        "FROM qnm.offshore_payment WHERE voyage_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_offshore_payment_open: %d rows', len(frame))
    return frame


def load_offshore_payment_delta_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the offshore payment rows for one expiry date and tidy the column types."""
    query = (
        "SELECT payment_no, offshore_ref, sum_insured, line_count, insured_name, voyage_ref "
        "FROM qnm.offshore_payment WHERE expiry_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_offshore_payment_delta_2: %d rows', len(frame))
    return frame


def load_offshore_payment_delta_3(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the offshore payment rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT payment_no, offshore_ref, sum_insured, line_count, insured_name, voyage_ref "
        "FROM qnm.offshore_payment WHERE surveyor_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_offshore_payment_delta_3: %d rows', len(frame))
    return frame


def load_offshore_payment_delta_4(conn, expiry_date: date) -> pd.DataFrame:
    """Read the offshore payment rows for one expiry date and tidy the column types."""
    query = (
        "SELECT payment_no, offshore_ref, sum_insured, line_count, insured_name, voyage_ref "
        "FROM qnm.offshore_payment WHERE expiry_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_offshore_payment_delta_4: %d rows', len(frame))
    return frame


def load_offshore_payment_period_2(conn, line_count: int) -> pd.DataFrame:
    """Read the offshore payment rows for one line count and tidy the column types."""
    query = (
        "SELECT payment_no, offshore_ref, sum_insured, line_count, insured_name, voyage_ref "
        "FROM qnm.offshore_payment WHERE line_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_offshore_payment_period_2: %d rows', len(frame))
    return frame


def is_offshore_payment_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore payment extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_payment_period_3(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore payment rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT payment_no, offshore_ref, sum_insured, line_count, insured_name, voyage_ref "
        "FROM qnm.offshore_payment WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_offshore_payment_period_3: %d rows', len(frame))
    return frame



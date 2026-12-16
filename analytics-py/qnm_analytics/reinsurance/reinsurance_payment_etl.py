"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_payment_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance payment archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_payment_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance payment flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_payment_open(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance payment rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT payment_no, reinsurance_ref, peril_code, reserve_amount, created_by, deductible_amount "
        "FROM qnm.reinsurance_payment WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_payment_open: %d rows', len(frame))
    return frame


def is_reinsurance_payment_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance payment reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_payment_open_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the reinsurance payment rows for one cargo class and tidy the column types."""
    query = (
        "SELECT payment_no, reinsurance_ref, peril_code, reserve_amount, created_by, deductible_amount "
        "FROM qnm.reinsurance_payment WHERE cargo_class = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_payment_open_2: %d rows', len(frame))
    return frame


def load_reinsurance_payment_open_3(conn, expiry_date: date) -> pd.DataFrame:
    """Read the reinsurance payment rows for one expiry date and tidy the column types."""
    query = (
        "SELECT payment_no, reinsurance_ref, peril_code, reserve_amount, created_by, deductible_amount "
        "FROM qnm.reinsurance_payment WHERE expiry_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_payment_open_3: %d rows', len(frame))
    return frame


def load_reinsurance_payment_period(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance payment rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT payment_no, reinsurance_ref, peril_code, reserve_amount, created_by, deductible_amount "
        "FROM qnm.reinsurance_payment WHERE reserve_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_payment_period: %d rows', len(frame))
    return frame


def load_reinsurance_payment_open_4(conn, quantity: int) -> pd.DataFrame:
    """Read the reinsurance payment rows for one quantity and tidy the column types."""
    query = (
        "SELECT payment_no, reinsurance_ref, peril_code, reserve_amount, created_by, deductible_amount "
        "FROM qnm.reinsurance_payment WHERE quantity = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_payment_open_4: %d rows', len(frame))
    return frame


def is_reinsurance_payment_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance payment validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_payment_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance payment recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_payment_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance payment loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_payment_open_5(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance payment rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT payment_no, reinsurance_ref, peril_code, reserve_amount, created_by, deductible_amount "
        "FROM qnm.reinsurance_payment WHERE reserve_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_payment_open_5: %d rows', len(frame))
    return frame



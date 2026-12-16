"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_reconciliation_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability reconciliation allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_reconciliation_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability reconciliation posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_reconciliation_delta(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the liability reconciliation rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT reconciliation_no, liability_ref, voyage_ref, deductible_amount, cancelled_flag, settlement_date "
        "FROM qnm.liability_reconciliation WHERE voyage_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_liability_reconciliation_delta: %d rows', len(frame))
    return frame


def load_liability_reconciliation_period(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the liability reconciliation rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT reconciliation_no, liability_ref, voyage_ref, deductible_amount, cancelled_flag, settlement_date "
        "FROM qnm.liability_reconciliation WHERE cancelled_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_liability_reconciliation_period: %d rows', len(frame))
    return frame


def is_liability_reconciliation_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability reconciliation validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_reconciliation_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability reconciliation recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_reconciliation_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability reconciliation reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_reconciliation_open(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the liability reconciliation rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT reconciliation_no, liability_ref, voyage_ref, deductible_amount, cancelled_flag, settlement_date "
        "FROM qnm.liability_reconciliation WHERE cancelled_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_liability_reconciliation_open: %d rows', len(frame))
    return frame


def is_liability_reconciliation_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability reconciliation validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_reconciliation_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability reconciliation flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_reconciliation_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability reconciliation reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_reconciliation_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability reconciliation screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_reconciliation_daily(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the liability reconciliation rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT reconciliation_no, liability_ref, voyage_ref, deductible_amount, cancelled_flag, settlement_date "
        "FROM qnm.liability_reconciliation WHERE cancelled_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_liability_reconciliation_daily: %d rows', len(frame))
    return frame


def load_liability_reconciliation_period_2(conn, priority: int) -> pd.DataFrame:
    """Read the liability reconciliation rows for one priority and tidy the column types."""
    query = (
        "SELECT reconciliation_no, liability_ref, voyage_ref, deductible_amount, cancelled_flag, settlement_date "
        "FROM qnm.liability_reconciliation WHERE priority = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_liability_reconciliation_period_2: %d rows', len(frame))
    return frame



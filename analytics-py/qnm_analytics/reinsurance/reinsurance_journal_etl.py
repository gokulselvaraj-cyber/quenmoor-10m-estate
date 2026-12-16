"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_journal_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance journal validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_journal_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance journal allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_journal_period(conn, container_count: int) -> pd.DataFrame:
    """Read the reinsurance journal rows for one container count and tidy the column types."""
    query = (
        "SELECT journal_no, reinsurance_ref, updated_ts, deductible_amount, gross_amount, treaty_ref "
        "FROM qnm.reinsurance_journal WHERE container_count = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_journal_period: %d rows', len(frame))
    return frame


def is_reinsurance_journal_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance journal re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_journal_period_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance journal rows for one net amount and tidy the column types."""
    query = (
        "SELECT journal_no, reinsurance_ref, updated_ts, deductible_amount, gross_amount, treaty_ref "
        "FROM qnm.reinsurance_journal WHERE net_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_journal_period_2: %d rows', len(frame))
    return frame


def load_reinsurance_journal_period_3(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance journal rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT journal_no, reinsurance_ref, updated_ts, deductible_amount, gross_amount, treaty_ref "
        "FROM qnm.reinsurance_journal WHERE deductible_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_journal_period_3: %d rows', len(frame))
    return frame


def is_reinsurance_journal_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance journal allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_journal_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance journal reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_journal_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance journal archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_journal_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance journal validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_journal_period_4(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance journal rows for one gross amount and tidy the column types."""
    query = (
        "SELECT journal_no, reinsurance_ref, updated_ts, deductible_amount, gross_amount, treaty_ref "
        "FROM qnm.reinsurance_journal WHERE gross_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_journal_period_4: %d rows', len(frame))
    return frame



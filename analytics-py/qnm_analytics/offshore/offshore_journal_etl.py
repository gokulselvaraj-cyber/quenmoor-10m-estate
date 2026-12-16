"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_journal_open(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the offshore journal rows for one sum insured and tidy the column types."""
    query = (
        "SELECT journal_no, offshore_ref, rate_pct, deductible_amount, expiry_date, container_count "
        "FROM qnm.offshore_journal WHERE sum_insured = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_offshore_journal_open: %d rows', len(frame))
    return frame


def is_offshore_journal_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore journal archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_journal_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore journal reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_journal_period(conn, container_count: int) -> pd.DataFrame:
    """Read the offshore journal rows for one container count and tidy the column types."""
    query = (
        "SELECT journal_no, offshore_ref, rate_pct, deductible_amount, expiry_date, container_count "
        "FROM qnm.offshore_journal WHERE container_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_offshore_journal_period: %d rows', len(frame))
    return frame


def load_offshore_journal_period_2(conn, priority: int) -> pd.DataFrame:
    """Read the offshore journal rows for one priority and tidy the column types."""
    query = (
        "SELECT journal_no, offshore_ref, rate_pct, deductible_amount, expiry_date, container_count "
        "FROM qnm.offshore_journal WHERE priority = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_offshore_journal_period_2: %d rows', len(frame))
    return frame


def load_offshore_journal_delta(conn, quantity: int) -> pd.DataFrame:
    """Read the offshore journal rows for one quantity and tidy the column types."""
    query = (
        "SELECT journal_no, offshore_ref, rate_pct, deductible_amount, expiry_date, container_count "
        "FROM qnm.offshore_journal WHERE quantity = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_offshore_journal_delta: %d rows', len(frame))
    return frame


def load_offshore_journal_delta_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the offshore journal rows for one sum insured and tidy the column types."""
    query = (
        "SELECT journal_no, offshore_ref, rate_pct, deductible_amount, expiry_date, container_count "
        "FROM qnm.offshore_journal WHERE sum_insured = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_offshore_journal_delta_2: %d rows', len(frame))
    return frame



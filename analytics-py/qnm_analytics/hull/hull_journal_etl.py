"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_journal_daily(conn, insured_name: str) -> pd.DataFrame:
    """Read the hull journal rows for one insured name and tidy the column types."""
    query = (
        "SELECT journal_no, hull_ref, treaty_ref, sum_insured, reserve_amount, created_by "
        "FROM qnm.hull_journal WHERE insured_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_journal_daily: %d rows', len(frame))
    return frame


def load_hull_journal_daily_2(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull journal rows for one hull ref and tidy the column types."""
    query = (
        "SELECT journal_no, hull_ref, treaty_ref, sum_insured, reserve_amount, created_by "
        "FROM qnm.hull_journal WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_journal_daily_2: %d rows', len(frame))
    return frame


def load_hull_journal_open(conn, insured_name: str) -> pd.DataFrame:
    """Read the hull journal rows for one insured name and tidy the column types."""
    query = (
        "SELECT journal_no, hull_ref, treaty_ref, sum_insured, reserve_amount, created_by "
        "FROM qnm.hull_journal WHERE insured_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_journal_open: %d rows', len(frame))
    return frame


def load_hull_journal_daily_3(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the hull journal rows for one tax amount and tidy the column types."""
    query = (
        "SELECT journal_no, hull_ref, treaty_ref, sum_insured, reserve_amount, created_by "
        "FROM qnm.hull_journal WHERE tax_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_journal_daily_3: %d rows', len(frame))
    return frame


def load_hull_journal_daily_4(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the hull journal rows for one sum insured and tidy the column types."""
    query = (
        "SELECT journal_no, hull_ref, treaty_ref, sum_insured, reserve_amount, created_by "
        "FROM qnm.hull_journal WHERE sum_insured = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_journal_daily_4: %d rows', len(frame))
    return frame


def load_hull_journal_open_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the hull journal rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT journal_no, hull_ref, treaty_ref, sum_insured, reserve_amount, created_by "
        "FROM qnm.hull_journal WHERE reserve_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_journal_open_2: %d rows', len(frame))
    return frame


def is_hull_journal_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull journal recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_journal_delta(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the hull journal rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT journal_no, hull_ref, treaty_ref, sum_insured, reserve_amount, created_by "
        "FROM qnm.hull_journal WHERE reserve_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_journal_delta: %d rows', len(frame))
    return frame


def load_hull_journal_open_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the hull journal rows for one insured name and tidy the column types."""
    query = (
        "SELECT journal_no, hull_ref, treaty_ref, sum_insured, reserve_amount, created_by "
        "FROM qnm.hull_journal WHERE insured_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_journal_open_3: %d rows', len(frame))
    return frame


def load_hull_journal_period(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the hull journal rows for one sum insured and tidy the column types."""
    query = (
        "SELECT journal_no, hull_ref, treaty_ref, sum_insured, reserve_amount, created_by "
        "FROM qnm.hull_journal WHERE sum_insured = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_journal_period: %d rows', len(frame))
    return frame



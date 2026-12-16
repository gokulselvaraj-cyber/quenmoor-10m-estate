"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_clause_delta(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the liability clause rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT clause_no, liability_ref, sum_insured, treaty_ref, reserve_amount, currency_code "
        "FROM qnm.liability_clause WHERE reserve_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_clause_delta: %d rows', len(frame))
    return frame


def load_liability_clause_daily(conn, clause_no: str) -> pd.DataFrame:
    """Read the liability clause rows for one clause no and tidy the column types."""
    query = (
        "SELECT clause_no, liability_ref, sum_insured, treaty_ref, reserve_amount, currency_code "
        "FROM qnm.liability_clause WHERE clause_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(clause_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_clause_daily: %d rows', len(frame))
    return frame


def load_liability_clause_period(conn, insured_name: str) -> pd.DataFrame:
    """Read the liability clause rows for one insured name and tidy the column types."""
    query = (
        "SELECT clause_no, liability_ref, sum_insured, treaty_ref, reserve_amount, currency_code "
        "FROM qnm.liability_clause WHERE insured_name = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_clause_period: %d rows', len(frame))
    return frame


def load_liability_clause_delta_2(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability clause rows for one liability ref and tidy the column types."""
    query = (
        "SELECT clause_no, liability_ref, sum_insured, treaty_ref, reserve_amount, currency_code "
        "FROM qnm.liability_clause WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_clause_delta_2: %d rows', len(frame))
    return frame


def load_liability_clause_delta_3(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the liability clause rows for one rate pct and tidy the column types."""
    query = (
        "SELECT clause_no, liability_ref, sum_insured, treaty_ref, reserve_amount, currency_code "
        "FROM qnm.liability_clause WHERE rate_pct = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_clause_delta_3: %d rows', len(frame))
    return frame


def load_liability_clause_delta_4(conn, clause_no: str) -> pd.DataFrame:
    """Read the liability clause rows for one clause no and tidy the column types."""
    query = (
        "SELECT clause_no, liability_ref, sum_insured, treaty_ref, reserve_amount, currency_code "
        "FROM qnm.liability_clause WHERE clause_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(clause_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_clause_delta_4: %d rows', len(frame))
    return frame


def load_liability_clause_daily_2(conn, status_code: str) -> pd.DataFrame:
    """Read the liability clause rows for one status code and tidy the column types."""
    query = (
        "SELECT clause_no, liability_ref, sum_insured, treaty_ref, reserve_amount, currency_code "
        "FROM qnm.liability_clause WHERE status_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_clause_daily_2: %d rows', len(frame))
    return frame


def load_liability_clause_daily_3(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the liability clause rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT clause_no, liability_ref, sum_insured, treaty_ref, reserve_amount, currency_code "
        "FROM qnm.liability_clause WHERE treaty_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_clause_daily_3: %d rows', len(frame))
    return frame


def is_liability_clause_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability clause re-rates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_clause_delta_5(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the liability clause rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT clause_no, liability_ref, sum_insured, treaty_ref, reserve_amount, currency_code "
        "FROM qnm.liability_clause WHERE reserve_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_clause_delta_5: %d rows', len(frame))
    return frame


def load_liability_clause_period_2(conn, clause_no: str) -> pd.DataFrame:
    """Read the liability clause rows for one clause no and tidy the column types."""
    query = (
        "SELECT clause_no, liability_ref, sum_insured, treaty_ref, reserve_amount, currency_code "
        "FROM qnm.liability_clause WHERE clause_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(clause_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_clause_period_2: %d rows', len(frame))
    return frame


def is_liability_clause_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability clause reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



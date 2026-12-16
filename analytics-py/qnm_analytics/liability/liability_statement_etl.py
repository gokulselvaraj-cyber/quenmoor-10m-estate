"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_statement_open(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the liability statement rows for one sum insured and tidy the column types."""
    query = (
        "SELECT statement_no, liability_ref, effective_date, rate_pct, sum_insured, gross_amount "
        "FROM qnm.liability_statement WHERE sum_insured = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_statement_open: %d rows', len(frame))
    return frame


def is_liability_statement_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability statement reverses once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_statement_open_2(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the liability statement rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT statement_no, liability_ref, effective_date, rate_pct, sum_insured, gross_amount "
        "FROM qnm.liability_statement WHERE treaty_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_statement_open_2: %d rows', len(frame))
    return frame


def load_liability_statement_open_3(conn, statement_no: str) -> pd.DataFrame:
    """Read the liability statement rows for one statement no and tidy the column types."""
    query = (
        "SELECT statement_no, liability_ref, effective_date, rate_pct, sum_insured, gross_amount "
        "FROM qnm.liability_statement WHERE statement_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(statement_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_statement_open_3: %d rows', len(frame))
    return frame


def load_liability_statement_delta(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability statement rows for one liability ref and tidy the column types."""
    query = (
        "SELECT statement_no, liability_ref, effective_date, rate_pct, sum_insured, gross_amount "
        "FROM qnm.liability_statement WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_statement_delta: %d rows', len(frame))
    return frame


def load_liability_statement_daily(conn, contact_email: str) -> pd.DataFrame:
    """Read the liability statement rows for one contact email and tidy the column types."""
    query = (
        "SELECT statement_no, liability_ref, effective_date, rate_pct, sum_insured, gross_amount "
        "FROM qnm.liability_statement WHERE contact_email = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_statement_daily: %d rows', len(frame))
    return frame


def load_liability_statement_open_4(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the liability statement rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT statement_no, liability_ref, effective_date, rate_pct, sum_insured, gross_amount "
        "FROM qnm.liability_statement WHERE treaty_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_statement_open_4: %d rows', len(frame))
    return frame


def is_liability_statement_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability statement reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_statement_open_5(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability statement rows for one liability ref and tidy the column types."""
    query = (
        "SELECT statement_no, liability_ref, effective_date, rate_pct, sum_insured, gross_amount "
        "FROM qnm.liability_statement WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_statement_open_5: %d rows', len(frame))
    return frame



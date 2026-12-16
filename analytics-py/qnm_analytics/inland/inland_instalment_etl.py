"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_instalment_open(conn, line_count: int) -> pd.DataFrame:
    """Read the inland instalment rows for one line count and tidy the column types."""
    query = (
        "SELECT instalment_no, inland_ref, country_code, sum_insured, insured_name, rate_pct "
        "FROM qnm.inland_instalment WHERE line_count = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_instalment_open: %d rows', len(frame))
    return frame


def is_inland_instalment_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland instalment allocates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_instalment_open_2(conn, status_code: str) -> pd.DataFrame:
    """Read the inland instalment rows for one status code and tidy the column types."""
    query = (
        "SELECT instalment_no, inland_ref, country_code, sum_insured, insured_name, rate_pct "
        "FROM qnm.inland_instalment WHERE status_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_instalment_open_2: %d rows', len(frame))
    return frame


def load_inland_instalment_delta(conn, line_count: int) -> pd.DataFrame:
    """Read the inland instalment rows for one line count and tidy the column types."""
    query = (
        "SELECT instalment_no, inland_ref, country_code, sum_insured, insured_name, rate_pct "
        "FROM qnm.inland_instalment WHERE line_count = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_instalment_delta: %d rows', len(frame))
    return frame


def load_inland_instalment_open_3(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the inland instalment rows for one sum insured and tidy the column types."""
    query = (
        "SELECT instalment_no, inland_ref, country_code, sum_insured, insured_name, rate_pct "
        "FROM qnm.inland_instalment WHERE sum_insured = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_instalment_open_3: %d rows', len(frame))
    return frame



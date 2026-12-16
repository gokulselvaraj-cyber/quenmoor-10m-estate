"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_port_period(conn, effective_date: date) -> pd.DataFrame:
    """Read the reinsurance port rows for one effective date and tidy the column types."""
    query = (
        "SELECT port_no, reinsurance_ref, status_code, reserve_amount, sum_insured, broker_ref "
        "FROM qnm.reinsurance_port WHERE effective_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_reinsurance_port_period: %d rows', len(frame))
    return frame


def load_reinsurance_port_period_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the reinsurance port rows for one broker ref and tidy the column types."""
    query = (
        "SELECT port_no, reinsurance_ref, status_code, reserve_amount, sum_insured, broker_ref "
        "FROM qnm.reinsurance_port WHERE broker_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_reinsurance_port_period_2: %d rows', len(frame))
    return frame


def load_reinsurance_port_delta(conn, expiry_date: date) -> pd.DataFrame:
    """Read the reinsurance port rows for one expiry date and tidy the column types."""
    query = (
        "SELECT port_no, reinsurance_ref, status_code, reserve_amount, sum_insured, broker_ref "
        "FROM qnm.reinsurance_port WHERE expiry_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_reinsurance_port_delta: %d rows', len(frame))
    return frame


def load_reinsurance_port_period_3(conn, cargo_class: str) -> pd.DataFrame:
    """Read the reinsurance port rows for one cargo class and tidy the column types."""
    query = (
        "SELECT port_no, reinsurance_ref, status_code, reserve_amount, sum_insured, broker_ref "
        "FROM qnm.reinsurance_port WHERE cargo_class = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_reinsurance_port_period_3: %d rows', len(frame))
    return frame


def load_reinsurance_port_open(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the reinsurance port rows for one sum insured and tidy the column types."""
    query = (
        "SELECT port_no, reinsurance_ref, status_code, reserve_amount, sum_insured, broker_ref "
        "FROM qnm.reinsurance_port WHERE sum_insured = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_reinsurance_port_open: %d rows', len(frame))
    return frame


def is_reinsurance_port_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance port archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_port_period_4(conn, status_code: str) -> pd.DataFrame:
    """Read the reinsurance port rows for one status code and tidy the column types."""
    query = (
        "SELECT port_no, reinsurance_ref, status_code, reserve_amount, sum_insured, broker_ref "
        "FROM qnm.reinsurance_port WHERE status_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_reinsurance_port_period_4: %d rows', len(frame))
    return frame


def load_reinsurance_port_daily(conn, broker_ref: str) -> pd.DataFrame:
    """Read the reinsurance port rows for one broker ref and tidy the column types."""
    query = (
        "SELECT port_no, reinsurance_ref, status_code, reserve_amount, sum_insured, broker_ref "
        "FROM qnm.reinsurance_port WHERE broker_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_reinsurance_port_daily: %d rows', len(frame))
    return frame


def is_reinsurance_port_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance port reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



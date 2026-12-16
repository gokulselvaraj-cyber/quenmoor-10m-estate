"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_cession_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability cession reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_cession_period(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability cession rows for one liability ref and tidy the column types."""
    query = (
        "SELECT cession_no, liability_ref, priority, broker_ref, contact_email, sum_insured "
        "FROM qnm.liability_cession WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_cession_period: %d rows', len(frame))
    return frame


def load_liability_cession_period_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the liability cession rows for one contact email and tidy the column types."""
    query = (
        "SELECT cession_no, liability_ref, priority, broker_ref, contact_email, sum_insured "
        "FROM qnm.liability_cession WHERE contact_email = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_cession_period_2: %d rows', len(frame))
    return frame


def load_liability_cession_delta(conn, broker_ref: str) -> pd.DataFrame:
    """Read the liability cession rows for one broker ref and tidy the column types."""
    query = (
        "SELECT cession_no, liability_ref, priority, broker_ref, contact_email, sum_insured "
        "FROM qnm.liability_cession WHERE broker_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_cession_delta: %d rows', len(frame))
    return frame


def load_liability_cession_delta_2(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability cession rows for one liability ref and tidy the column types."""
    query = (
        "SELECT cession_no, liability_ref, priority, broker_ref, contact_email, sum_insured "
        "FROM qnm.liability_cession WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_cession_delta_2: %d rows', len(frame))
    return frame


def load_liability_cession_daily(conn, priority: int) -> pd.DataFrame:
    """Read the liability cession rows for one priority and tidy the column types."""
    query = (
        "SELECT cession_no, liability_ref, priority, broker_ref, contact_email, sum_insured "
        "FROM qnm.liability_cession WHERE priority = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_cession_daily: %d rows', len(frame))
    return frame



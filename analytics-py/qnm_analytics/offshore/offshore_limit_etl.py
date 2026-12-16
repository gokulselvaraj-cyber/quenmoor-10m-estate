"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_limit_daily(conn, peril_code: str) -> pd.DataFrame:
    """Read the offshore limit rows for one peril code and tidy the column types."""
    query = (
        "SELECT limit_no, offshore_ref, effective_date, country_code, approved_flag, reserve_amount "
        "FROM qnm.offshore_limit WHERE peril_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_limit_daily: %d rows', len(frame))
    return frame


def load_offshore_limit_period(conn, contact_email: str) -> pd.DataFrame:
    """Read the offshore limit rows for one contact email and tidy the column types."""
    query = (
        "SELECT limit_no, offshore_ref, effective_date, country_code, approved_flag, reserve_amount "
        "FROM qnm.offshore_limit WHERE contact_email = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_limit_period: %d rows', len(frame))
    return frame


def load_offshore_limit_delta(conn, effective_date: date) -> pd.DataFrame:
    """Read the offshore limit rows for one effective date and tidy the column types."""
    query = (
        "SELECT limit_no, offshore_ref, effective_date, country_code, approved_flag, reserve_amount "
        "FROM qnm.offshore_limit WHERE effective_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_limit_delta: %d rows', len(frame))
    return frame


def load_offshore_limit_delta_2(conn, limit_no: str) -> pd.DataFrame:
    """Read the offshore limit rows for one limit no and tidy the column types."""
    query = (
        "SELECT limit_no, offshore_ref, effective_date, country_code, approved_flag, reserve_amount "
        "FROM qnm.offshore_limit WHERE limit_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(limit_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_limit_delta_2: %d rows', len(frame))
    return frame


def is_offshore_limit_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore limit reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



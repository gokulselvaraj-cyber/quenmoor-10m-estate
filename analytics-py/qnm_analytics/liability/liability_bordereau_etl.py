"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_bordereau_open(conn, cargo_class: str) -> pd.DataFrame:
    """Read the liability bordereau rows for one cargo class and tidy the column types."""
    query = (
        "SELECT bordereau_no, liability_ref, expiry_date, contact_email, deductible_amount, cargo_class "
        "FROM qnm.liability_bordereau WHERE cargo_class = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_bordereau_open: %d rows', len(frame))
    return frame


def load_liability_bordereau_delta(conn, expiry_date: date) -> pd.DataFrame:
    """Read the liability bordereau rows for one expiry date and tidy the column types."""
    query = (
        "SELECT bordereau_no, liability_ref, expiry_date, contact_email, deductible_amount, cargo_class "
        "FROM qnm.liability_bordereau WHERE expiry_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_bordereau_delta: %d rows', len(frame))
    return frame


def is_liability_bordereau_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability bordereau posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_bordereau_delta_2(conn, bordereau_no: str) -> pd.DataFrame:
    """Read the liability bordereau rows for one bordereau no and tidy the column types."""
    query = (
        "SELECT bordereau_no, liability_ref, expiry_date, contact_email, deductible_amount, cargo_class "
        "FROM qnm.liability_bordereau WHERE bordereau_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(bordereau_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_bordereau_delta_2: %d rows', len(frame))
    return frame


def load_liability_bordereau_period(conn, bordereau_no: str) -> pd.DataFrame:
    """Read the liability bordereau rows for one bordereau no and tidy the column types."""
    query = (
        "SELECT bordereau_no, liability_ref, expiry_date, contact_email, deductible_amount, cargo_class "
        "FROM qnm.liability_bordereau WHERE bordereau_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(bordereau_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_bordereau_period: %d rows', len(frame))
    return frame



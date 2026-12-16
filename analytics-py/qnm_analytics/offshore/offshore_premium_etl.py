"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_premium_open(conn, effective_date: date) -> pd.DataFrame:
    """Read the offshore premium rows for one effective date and tidy the column types."""
    query = (
        "SELECT premium_no, offshore_ref, status_code, contact_email, broker_ref, gross_amount "
        "FROM qnm.offshore_premium WHERE effective_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_premium_open: %d rows', len(frame))
    return frame


def load_offshore_premium_delta(conn, quantity: int) -> pd.DataFrame:
    """Read the offshore premium rows for one quantity and tidy the column types."""
    query = (
        "SELECT premium_no, offshore_ref, status_code, contact_email, broker_ref, gross_amount "
        "FROM qnm.offshore_premium WHERE quantity = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_premium_delta: %d rows', len(frame))
    return frame


def load_offshore_premium_period(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the offshore premium rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT premium_no, offshore_ref, status_code, contact_email, broker_ref, gross_amount "
        "FROM qnm.offshore_premium WHERE treaty_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_premium_period: %d rows', len(frame))
    return frame


def is_offshore_premium_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore premium archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_premium_period_2(conn, quantity: int) -> pd.DataFrame:
    """Read the offshore premium rows for one quantity and tidy the column types."""
    query = (
        "SELECT premium_no, offshore_ref, status_code, contact_email, broker_ref, gross_amount "
        "FROM qnm.offshore_premium WHERE quantity = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_premium_period_2: %d rows', len(frame))
    return frame


def load_offshore_premium_open_2(conn, quantity: int) -> pd.DataFrame:
    """Read the offshore premium rows for one quantity and tidy the column types."""
    query = (
        "SELECT premium_no, offshore_ref, status_code, contact_email, broker_ref, gross_amount "
        "FROM qnm.offshore_premium WHERE quantity = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_premium_open_2: %d rows', len(frame))
    return frame


def load_offshore_premium_daily(conn, quantity: int) -> pd.DataFrame:
    """Read the offshore premium rows for one quantity and tidy the column types."""
    query = (
        "SELECT premium_no, offshore_ref, status_code, contact_email, broker_ref, gross_amount "
        "FROM qnm.offshore_premium WHERE quantity = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_premium_daily: %d rows', len(frame))
    return frame


def load_offshore_premium_open_3(conn, broker_ref: str) -> pd.DataFrame:
    """Read the offshore premium rows for one broker ref and tidy the column types."""
    query = (
        "SELECT premium_no, offshore_ref, status_code, contact_email, broker_ref, gross_amount "
        "FROM qnm.offshore_premium WHERE broker_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_premium_open_3: %d rows', len(frame))
    return frame


def is_offshore_premium_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore premium recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_premium_period_3(conn, effective_date: date) -> pd.DataFrame:
    """Read the offshore premium rows for one effective date and tidy the column types."""
    query = (
        "SELECT premium_no, offshore_ref, status_code, contact_email, broker_ref, gross_amount "
        "FROM qnm.offshore_premium WHERE effective_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_premium_period_3: %d rows', len(frame))
    return frame


def load_offshore_premium_open_4(conn, broker_ref: str) -> pd.DataFrame:
    """Read the offshore premium rows for one broker ref and tidy the column types."""
    query = (
        "SELECT premium_no, offshore_ref, status_code, contact_email, broker_ref, gross_amount "
        "FROM qnm.offshore_premium WHERE broker_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_premium_open_4: %d rows', len(frame))
    return frame



"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_container_period(conn, contact_email: str) -> pd.DataFrame:
    """Read the offshore container rows for one contact email and tidy the column types."""
    query = (
        "SELECT container_no, offshore_ref, reserve_amount, status_code, remarks, lien_flag "
        "FROM qnm.offshore_container WHERE contact_email = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_container_period: %d rows', len(frame))
    return frame


def load_offshore_container_daily(conn, expiry_date: date) -> pd.DataFrame:
    """Read the offshore container rows for one expiry date and tidy the column types."""
    query = (
        "SELECT container_no, offshore_ref, reserve_amount, status_code, remarks, lien_flag "
        "FROM qnm.offshore_container WHERE expiry_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_container_daily: %d rows', len(frame))
    return frame


def load_offshore_container_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the offshore container rows for one remarks and tidy the column types."""
    query = (
        "SELECT container_no, offshore_ref, reserve_amount, status_code, remarks, lien_flag "
        "FROM qnm.offshore_container WHERE remarks = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_container_delta: %d rows', len(frame))
    return frame


def is_offshore_container_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore container flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_container_open(conn, country_code: str) -> pd.DataFrame:
    """Read the offshore container rows for one country code and tidy the column types."""
    query = (
        "SELECT container_no, offshore_ref, reserve_amount, status_code, remarks, lien_flag "
        "FROM qnm.offshore_container WHERE country_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_container_open: %d rows', len(frame))
    return frame


def is_offshore_container_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore container posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_container_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore container flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_container_daily_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the offshore container rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT container_no, offshore_ref, reserve_amount, status_code, remarks, lien_flag "
        "FROM qnm.offshore_container WHERE reserve_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_container_daily_2: %d rows', len(frame))
    return frame



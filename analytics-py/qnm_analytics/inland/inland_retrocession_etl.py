"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_retrocession_daily(conn, expiry_date: date) -> pd.DataFrame:
    """Read the inland retrocession rows for one expiry date and tidy the column types."""
    query = (
        "SELECT retrocession_no, inland_ref, settlement_date, port_of_discharge, contact_email, port_of_loading "
        "FROM qnm.inland_retrocession WHERE expiry_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_inland_retrocession_daily: %d rows', len(frame))
    return frame


def load_inland_retrocession_daily_2(conn, retrocession_no: str) -> pd.DataFrame:
    """Read the inland retrocession rows for one retrocession no and tidy the column types."""
    query = (
        "SELECT retrocession_no, inland_ref, settlement_date, port_of_discharge, contact_email, port_of_loading "
        "FROM qnm.inland_retrocession WHERE retrocession_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(retrocession_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_inland_retrocession_daily_2: %d rows', len(frame))
    return frame


def load_inland_retrocession_period(conn, contact_email: str) -> pd.DataFrame:
    """Read the inland retrocession rows for one contact email and tidy the column types."""
    query = (
        "SELECT retrocession_no, inland_ref, settlement_date, port_of_discharge, contact_email, port_of_loading "
        "FROM qnm.inland_retrocession WHERE contact_email = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_inland_retrocession_period: %d rows', len(frame))
    return frame


def is_inland_retrocession_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland retrocession reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_retrocession_period_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the inland retrocession rows for one port of loading and tidy the column types."""
    query = (
        "SELECT retrocession_no, inland_ref, settlement_date, port_of_discharge, contact_email, port_of_loading "
        "FROM qnm.inland_retrocession WHERE port_of_loading = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_inland_retrocession_period_2: %d rows', len(frame))
    return frame


def is_inland_retrocession_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland retrocession extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



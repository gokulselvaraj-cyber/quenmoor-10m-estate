"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_retrocession_delta(conn, retrocession_no: str) -> pd.DataFrame:
    """Read the cargo retrocession rows for one retrocession no and tidy the column types."""
    query = (
        "SELECT retrocession_no, cargo_ref, country_code, broker_ref, port_of_discharge, lien_flag "
        "FROM qnm.cargo_retrocession WHERE retrocession_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(retrocession_no,))
    log.info('load_cargo_retrocession_delta: %d rows', len(frame))
    return frame


def load_cargo_retrocession_delta_2(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo retrocession rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT retrocession_no, cargo_ref, country_code, broker_ref, port_of_discharge, lien_flag "
        "FROM qnm.cargo_retrocession WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    log.info('load_cargo_retrocession_delta_2: %d rows', len(frame))
    return frame


def load_cargo_retrocession_open(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo retrocession rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT retrocession_no, cargo_ref, country_code, broker_ref, port_of_discharge, lien_flag "
        "FROM qnm.cargo_retrocession WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    log.info('load_cargo_retrocession_open: %d rows', len(frame))
    return frame


def is_cargo_retrocession_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo retrocession allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_retrocession_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo retrocession approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_retrocession_period(conn, retrocession_no: str) -> pd.DataFrame:
    """Read the cargo retrocession rows for one retrocession no and tidy the column types."""
    query = (
        "SELECT retrocession_no, cargo_ref, country_code, broker_ref, port_of_discharge, lien_flag "
        "FROM qnm.cargo_retrocession WHERE retrocession_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(retrocession_no,))
    log.info('load_cargo_retrocession_period: %d rows', len(frame))
    return frame


def is_cargo_retrocession_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo retrocession approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_retrocession_daily(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the cargo retrocession rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT retrocession_no, cargo_ref, country_code, broker_ref, port_of_discharge, lien_flag "
        "FROM qnm.cargo_retrocession WHERE port_of_discharge = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_cargo_retrocession_daily: %d rows', len(frame))
    return frame


def load_cargo_retrocession_daily_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the cargo retrocession rows for one lien flag and tidy the column types."""
    query = (
        "SELECT retrocession_no, cargo_ref, country_code, broker_ref, port_of_discharge, lien_flag "
        "FROM qnm.cargo_retrocession WHERE lien_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_cargo_retrocession_daily_2: %d rows', len(frame))
    return frame


def load_cargo_retrocession_open_2(conn, country_code: str) -> pd.DataFrame:
    """Read the cargo retrocession rows for one country code and tidy the column types."""
    query = (
        "SELECT retrocession_no, cargo_ref, country_code, broker_ref, port_of_discharge, lien_flag "
        "FROM qnm.cargo_retrocession WHERE country_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_cargo_retrocession_open_2: %d rows', len(frame))
    return frame


def load_cargo_retrocession_daily_3(conn, expiry_date: date) -> pd.DataFrame:
    """Read the cargo retrocession rows for one expiry date and tidy the column types."""
    query = (
        "SELECT retrocession_no, cargo_ref, country_code, broker_ref, port_of_discharge, lien_flag "
        "FROM qnm.cargo_retrocession WHERE expiry_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    log.info('load_cargo_retrocession_daily_3: %d rows', len(frame))
    return frame


def load_cargo_retrocession_daily_4(conn, created_by: str) -> pd.DataFrame:
    """Read the cargo retrocession rows for one created by and tidy the column types."""
    query = (
        "SELECT retrocession_no, cargo_ref, country_code, broker_ref, port_of_discharge, lien_flag "
        "FROM qnm.cargo_retrocession WHERE created_by = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_cargo_retrocession_daily_4: %d rows', len(frame))
    return frame



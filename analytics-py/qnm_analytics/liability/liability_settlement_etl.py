"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_settlement_daily(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the liability settlement rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT settlement_no, liability_ref, currency_code, approved_flag, priority, port_of_loading "
        "FROM qnm.liability_settlement WHERE treaty_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_liability_settlement_daily: %d rows', len(frame))
    return frame


def load_liability_settlement_delta(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability settlement rows for one liability ref and tidy the column types."""
    query = (
        "SELECT settlement_no, liability_ref, currency_code, approved_flag, priority, port_of_loading "
        "FROM qnm.liability_settlement WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    log.info('load_liability_settlement_delta: %d rows', len(frame))
    return frame


def load_liability_settlement_period(conn, settlement_no: str) -> pd.DataFrame:
    """Read the liability settlement rows for one settlement no and tidy the column types."""
    query = (
        "SELECT settlement_no, liability_ref, currency_code, approved_flag, priority, port_of_loading "
        "FROM qnm.liability_settlement WHERE settlement_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_no,))
    log.info('load_liability_settlement_period: %d rows', len(frame))
    return frame


def load_liability_settlement_daily_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the liability settlement rows for one approved flag and tidy the column types."""
    query = (
        "SELECT settlement_no, liability_ref, currency_code, approved_flag, priority, port_of_loading "
        "FROM qnm.liability_settlement WHERE approved_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    log.info('load_liability_settlement_daily_2: %d rows', len(frame))
    return frame


def is_liability_settlement_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability settlement archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_settlement_delta_2(conn, settlement_no: str) -> pd.DataFrame:
    """Read the liability settlement rows for one settlement no and tidy the column types."""
    query = (
        "SELECT settlement_no, liability_ref, currency_code, approved_flag, priority, port_of_loading "
        "FROM qnm.liability_settlement WHERE settlement_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_no,))
    log.info('load_liability_settlement_delta_2: %d rows', len(frame))
    return frame


def load_liability_settlement_daily_3(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the liability settlement rows for one port of loading and tidy the column types."""
    query = (
        "SELECT settlement_no, liability_ref, currency_code, approved_flag, priority, port_of_loading "
        "FROM qnm.liability_settlement WHERE port_of_loading = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_liability_settlement_daily_3: %d rows', len(frame))
    return frame


def is_liability_settlement_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability settlement posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_settlement_delta_3(conn, currency_code: str) -> pd.DataFrame:
    """Read the liability settlement rows for one currency code and tidy the column types."""
    query = (
        "SELECT settlement_no, liability_ref, currency_code, approved_flag, priority, port_of_loading "
        "FROM qnm.liability_settlement WHERE currency_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_liability_settlement_delta_3: %d rows', len(frame))
    return frame


def load_liability_settlement_delta_4(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the liability settlement rows for one approved flag and tidy the column types."""
    query = (
        "SELECT settlement_no, liability_ref, currency_code, approved_flag, priority, port_of_loading "
        "FROM qnm.liability_settlement WHERE approved_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    log.info('load_liability_settlement_delta_4: %d rows', len(frame))
    return frame


def is_liability_settlement_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability settlement extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_settlement_open(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the liability settlement rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT settlement_no, liability_ref, currency_code, approved_flag, priority, port_of_loading "
        "FROM qnm.liability_settlement WHERE reserve_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    log.info('load_liability_settlement_open: %d rows', len(frame))
    return frame


def is_liability_settlement_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability settlement allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_settlement_daily_4(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the liability settlement rows for one approved flag and tidy the column types."""
    query = (
        "SELECT settlement_no, liability_ref, currency_code, approved_flag, priority, port_of_loading "
        "FROM qnm.liability_settlement WHERE approved_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    log.info('load_liability_settlement_daily_4: %d rows', len(frame))
    return frame



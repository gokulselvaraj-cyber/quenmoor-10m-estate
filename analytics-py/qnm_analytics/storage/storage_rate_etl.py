"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_rate_period(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage rate rows for one storage ref and tidy the column types."""
    query = (
        "SELECT rate_no, storage_ref, quantity, status_code, approved_flag, port_of_loading "
        "FROM qnm.storage_rate WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    log.info('load_storage_rate_period: %d rows', len(frame))
    return frame


def is_storage_rate_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage rate reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_rate_period_2(conn, quantity: int) -> pd.DataFrame:
    """Read the storage rate rows for one quantity and tidy the column types."""
    query = (
        "SELECT rate_no, storage_ref, quantity, status_code, approved_flag, port_of_loading "
        "FROM qnm.storage_rate WHERE quantity = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_storage_rate_period_2: %d rows', len(frame))
    return frame


def load_storage_rate_daily(conn, vessel_name: str) -> pd.DataFrame:
    """Read the storage rate rows for one vessel name and tidy the column types."""
    query = (
        "SELECT rate_no, storage_ref, quantity, status_code, approved_flag, port_of_loading "
        "FROM qnm.storage_rate WHERE vessel_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_storage_rate_daily: %d rows', len(frame))
    return frame


def is_storage_rate_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage rate recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_rate_open(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the storage rate rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT rate_no, storage_ref, quantity, status_code, approved_flag, port_of_loading "
        "FROM qnm.storage_rate WHERE deductible_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    log.info('load_storage_rate_open: %d rows', len(frame))
    return frame


def is_storage_rate_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage rate reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_rate_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage rate reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_rate_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage rate loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_rate_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage rate approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_rate_open_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the storage rate rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT rate_no, storage_ref, quantity, status_code, approved_flag, port_of_loading "
        "FROM qnm.storage_rate WHERE port_of_discharge = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_storage_rate_open_2: %d rows', len(frame))
    return frame


def load_storage_rate_open_3(conn, vessel_name: str) -> pd.DataFrame:
    """Read the storage rate rows for one vessel name and tidy the column types."""
    query = (
        "SELECT rate_no, storage_ref, quantity, status_code, approved_flag, port_of_loading "
        "FROM qnm.storage_rate WHERE vessel_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_storage_rate_open_3: %d rows', len(frame))
    return frame


def load_storage_rate_daily_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the storage rate rows for one effective date and tidy the column types."""
    query = (
        "SELECT rate_no, storage_ref, quantity, status_code, approved_flag, port_of_loading "
        "FROM qnm.storage_rate WHERE effective_date = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    log.info('load_storage_rate_daily_2: %d rows', len(frame))
    return frame



"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_instalment_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage instalment approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_instalment_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage instalment flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_instalment_daily(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the storage instalment rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT instalment_no, storage_ref, country_code, port_of_discharge, insured_name, reserve_amount "
        "FROM qnm.storage_instalment WHERE cancelled_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_instalment_daily: %d rows', len(frame))
    return frame


def is_storage_instalment_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage instalment allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_instalment_open(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the storage instalment rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT instalment_no, storage_ref, country_code, port_of_discharge, insured_name, reserve_amount "
        "FROM qnm.storage_instalment WHERE surveyor_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_instalment_open: %d rows', len(frame))
    return frame


def load_storage_instalment_delta(conn, effective_date: date) -> pd.DataFrame:
    """Read the storage instalment rows for one effective date and tidy the column types."""
    query = (
        "SELECT instalment_no, storage_ref, country_code, port_of_discharge, insured_name, reserve_amount "
        "FROM qnm.storage_instalment WHERE effective_date = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_instalment_delta: %d rows', len(frame))
    return frame


def is_storage_instalment_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage instalment re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_instalment_period(conn, cargo_class: str) -> pd.DataFrame:
    """Read the storage instalment rows for one cargo class and tidy the column types."""
    query = (
        "SELECT instalment_no, storage_ref, country_code, port_of_discharge, insured_name, reserve_amount "
        "FROM qnm.storage_instalment WHERE cargo_class = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_instalment_period: %d rows', len(frame))
    return frame



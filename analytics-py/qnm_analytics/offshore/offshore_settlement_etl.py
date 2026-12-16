"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_settlement_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore settlement loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_settlement_daily(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the offshore settlement rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT settlement_no, offshore_ref, port_of_discharge, reserve_amount, tax_amount, priority "
        "FROM qnm.offshore_settlement WHERE reserve_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_settlement_daily: %d rows', len(frame))
    return frame


def is_offshore_settlement_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore settlement validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_settlement_open(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the offshore settlement rows for one tax amount and tidy the column types."""
    query = (
        "SELECT settlement_no, offshore_ref, port_of_discharge, reserve_amount, tax_amount, priority "
        "FROM qnm.offshore_settlement WHERE tax_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_settlement_open: %d rows', len(frame))
    return frame


def is_offshore_settlement_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore settlement reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_settlement_open_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the offshore settlement rows for one settlement date and tidy the column types."""
    query = (
        "SELECT settlement_no, offshore_ref, port_of_discharge, reserve_amount, tax_amount, priority "
        "FROM qnm.offshore_settlement WHERE settlement_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_settlement_open_2: %d rows', len(frame))
    return frame


def load_offshore_settlement_open_3(conn, priority: int) -> pd.DataFrame:
    """Read the offshore settlement rows for one priority and tidy the column types."""
    query = (
        "SELECT settlement_no, offshore_ref, port_of_discharge, reserve_amount, tax_amount, priority "
        "FROM qnm.offshore_settlement WHERE priority = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_settlement_open_3: %d rows', len(frame))
    return frame


def load_offshore_settlement_delta(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore settlement rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT settlement_no, offshore_ref, port_of_discharge, reserve_amount, tax_amount, priority "
        "FROM qnm.offshore_settlement WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_settlement_delta: %d rows', len(frame))
    return frame


def load_offshore_settlement_daily_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the offshore settlement rows for one settlement date and tidy the column types."""
    query = (
        "SELECT settlement_no, offshore_ref, port_of_discharge, reserve_amount, tax_amount, priority "
        "FROM qnm.offshore_settlement WHERE settlement_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_settlement_daily_2: %d rows', len(frame))
    return frame


def load_offshore_settlement_daily_3(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore settlement rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT settlement_no, offshore_ref, port_of_discharge, reserve_amount, tax_amount, priority "
        "FROM qnm.offshore_settlement WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_settlement_daily_3: %d rows', len(frame))
    return frame


def is_offshore_settlement_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore settlement enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



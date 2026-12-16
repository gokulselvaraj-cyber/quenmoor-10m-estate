"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_quote_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine quote validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_quote_period(conn, settlement_date: date) -> pd.DataFrame:
    """Read the marine quote rows for one settlement date and tidy the column types."""
    query = (
        "SELECT quote_no, marine_ref, quantity, reserve_amount, country_code, net_amount "
        "FROM qnm.marine_quote WHERE settlement_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_quote_period: %d rows', len(frame))
    return frame


def is_marine_quote_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine quote loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_quote_open(conn, country_code: str) -> pd.DataFrame:
    """Read the marine quote rows for one country code and tidy the column types."""
    query = (
        "SELECT quote_no, marine_ref, quantity, reserve_amount, country_code, net_amount "
        "FROM qnm.marine_quote WHERE country_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_quote_open: %d rows', len(frame))
    return frame


def load_marine_quote_period_2(conn, quantity: int) -> pd.DataFrame:
    """Read the marine quote rows for one quantity and tidy the column types."""
    query = (
        "SELECT quote_no, marine_ref, quantity, reserve_amount, country_code, net_amount "
        "FROM qnm.marine_quote WHERE quantity = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_quote_period_2: %d rows', len(frame))
    return frame


def load_marine_quote_open_2(conn, quote_no: str) -> pd.DataFrame:
    """Read the marine quote rows for one quote no and tidy the column types."""
    query = (
        "SELECT quote_no, marine_ref, quantity, reserve_amount, country_code, net_amount "
        "FROM qnm.marine_quote WHERE quote_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(quote_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_quote_open_2: %d rows', len(frame))
    return frame



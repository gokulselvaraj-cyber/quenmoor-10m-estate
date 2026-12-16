"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_quote_delta(conn, quote_no: str) -> pd.DataFrame:
    """Read the liability quote rows for one quote no and tidy the column types."""
    query = (
        "SELECT quote_no, liability_ref, gross_amount, remarks, voyage_ref, treaty_ref "
        "FROM qnm.liability_quote WHERE quote_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(quote_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_quote_delta: %d rows', len(frame))
    return frame


def load_liability_quote_open(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the liability quote rows for one tax amount and tidy the column types."""
    query = (
        "SELECT quote_no, liability_ref, gross_amount, remarks, voyage_ref, treaty_ref "
        "FROM qnm.liability_quote WHERE tax_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_quote_open: %d rows', len(frame))
    return frame


def load_liability_quote_open_2(conn, quote_no: str) -> pd.DataFrame:
    """Read the liability quote rows for one quote no and tidy the column types."""
    query = (
        "SELECT quote_no, liability_ref, gross_amount, remarks, voyage_ref, treaty_ref "
        "FROM qnm.liability_quote WHERE quote_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(quote_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_quote_open_2: %d rows', len(frame))
    return frame


def is_liability_quote_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability quote approves for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_quote_period(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability quote rows for one liability ref and tidy the column types."""
    query = (
        "SELECT quote_no, liability_ref, gross_amount, remarks, voyage_ref, treaty_ref "
        "FROM qnm.liability_quote WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_quote_period: %d rows', len(frame))
    return frame


def load_liability_quote_period_2(conn, quote_no: str) -> pd.DataFrame:
    """Read the liability quote rows for one quote no and tidy the column types."""
    query = (
        "SELECT quote_no, liability_ref, gross_amount, remarks, voyage_ref, treaty_ref "
        "FROM qnm.liability_quote WHERE quote_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(quote_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_quote_period_2: %d rows', len(frame))
    return frame


def load_liability_quote_period_3(conn, quantity: int) -> pd.DataFrame:
    """Read the liability quote rows for one quantity and tidy the column types."""
    query = (
        "SELECT quote_no, liability_ref, gross_amount, remarks, voyage_ref, treaty_ref "
        "FROM qnm.liability_quote WHERE quantity = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_quote_period_3: %d rows', len(frame))
    return frame


def load_liability_quote_delta_2(conn, quantity: int) -> pd.DataFrame:
    """Read the liability quote rows for one quantity and tidy the column types."""
    query = (
        "SELECT quote_no, liability_ref, gross_amount, remarks, voyage_ref, treaty_ref "
        "FROM qnm.liability_quote WHERE quantity = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_quote_delta_2: %d rows', len(frame))
    return frame


def load_liability_quote_daily(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the liability quote rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT quote_no, liability_ref, gross_amount, remarks, voyage_ref, treaty_ref "
        "FROM qnm.liability_quote WHERE treaty_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_quote_daily: %d rows', len(frame))
    return frame



"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_instalment_open(conn, expiry_date: date) -> pd.DataFrame:
    """Read the cargo instalment rows for one expiry date and tidy the column types."""
    query = (
        "SELECT instalment_no, cargo_ref, cargo_class, cancelled_flag, settlement_date, expiry_date "
        "FROM qnm.cargo_instalment WHERE expiry_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_cargo_instalment_open: %d rows', len(frame))
    return frame


def load_cargo_instalment_open_2(conn, quantity: int) -> pd.DataFrame:
    """Read the cargo instalment rows for one quantity and tidy the column types."""
    query = (
        "SELECT instalment_no, cargo_ref, cargo_class, cancelled_flag, settlement_date, expiry_date "
        "FROM qnm.cargo_instalment WHERE quantity = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_cargo_instalment_open_2: %d rows', len(frame))
    return frame


def load_cargo_instalment_open_3(conn, status_code: str) -> pd.DataFrame:
    """Read the cargo instalment rows for one status code and tidy the column types."""
    query = (
        "SELECT instalment_no, cargo_ref, cargo_class, cancelled_flag, settlement_date, expiry_date "
        "FROM qnm.cargo_instalment WHERE status_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_cargo_instalment_open_3: %d rows', len(frame))
    return frame


def is_cargo_instalment_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo instalment validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_instalment_period(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo instalment rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT instalment_no, cargo_ref, cargo_class, cancelled_flag, settlement_date, expiry_date "
        "FROM qnm.cargo_instalment WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_cargo_instalment_period: %d rows', len(frame))
    return frame



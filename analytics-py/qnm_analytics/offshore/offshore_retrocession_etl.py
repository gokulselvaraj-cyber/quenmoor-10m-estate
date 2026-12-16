"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_retrocession_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore retrocession posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_retrocession_delta(conn, status_code: str) -> pd.DataFrame:
    """Read the offshore retrocession rows for one status code and tidy the column types."""
    query = (
        "SELECT retrocession_no, offshore_ref, lien_flag, approved_flag, quantity, priority "
        "FROM qnm.offshore_retrocession WHERE status_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_offshore_retrocession_delta: %d rows', len(frame))
    return frame


def load_offshore_retrocession_period(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the offshore retrocession rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT retrocession_no, offshore_ref, lien_flag, approved_flag, quantity, priority "
        "FROM qnm.offshore_retrocession WHERE deductible_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    log.info('load_offshore_retrocession_period: %d rows', len(frame))
    return frame


def is_offshore_retrocession_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore retrocession allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_retrocession_open(conn, settlement_date: date) -> pd.DataFrame:
    """Read the offshore retrocession rows for one settlement date and tidy the column types."""
    query = (
        "SELECT retrocession_no, offshore_ref, lien_flag, approved_flag, quantity, priority "
        "FROM qnm.offshore_retrocession WHERE settlement_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    log.info('load_offshore_retrocession_open: %d rows', len(frame))
    return frame


def load_offshore_retrocession_period_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the offshore retrocession rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT retrocession_no, offshore_ref, lien_flag, approved_flag, quantity, priority "
        "FROM qnm.offshore_retrocession WHERE deductible_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    log.info('load_offshore_retrocession_period_2: %d rows', len(frame))
    return frame


def load_offshore_retrocession_period_3(conn, retrocession_no: str) -> pd.DataFrame:
    """Read the offshore retrocession rows for one retrocession no and tidy the column types."""
    query = (
        "SELECT retrocession_no, offshore_ref, lien_flag, approved_flag, quantity, priority "
        "FROM qnm.offshore_retrocession WHERE retrocession_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(retrocession_no,))
    log.info('load_offshore_retrocession_period_3: %d rows', len(frame))
    return frame


def load_offshore_retrocession_daily(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the offshore retrocession rows for one lien flag and tidy the column types."""
    query = (
        "SELECT retrocession_no, offshore_ref, lien_flag, approved_flag, quantity, priority "
        "FROM qnm.offshore_retrocession WHERE lien_flag = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_offshore_retrocession_daily: %d rows', len(frame))
    return frame


def is_offshore_retrocession_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore retrocession allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_retrocession_delta_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the offshore retrocession rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT retrocession_no, offshore_ref, lien_flag, approved_flag, quantity, priority "
        "FROM qnm.offshore_retrocession WHERE deductible_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    log.info('load_offshore_retrocession_delta_2: %d rows', len(frame))
    return frame


def load_offshore_retrocession_delta_3(conn, quantity: int) -> pd.DataFrame:
    """Read the offshore retrocession rows for one quantity and tidy the column types."""
    query = (
        "SELECT retrocession_no, offshore_ref, lien_flag, approved_flag, quantity, priority "
        "FROM qnm.offshore_retrocession WHERE quantity = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_offshore_retrocession_delta_3: %d rows', len(frame))
    return frame


def load_offshore_retrocession_period_4(conn, status_code: str) -> pd.DataFrame:
    """Read the offshore retrocession rows for one status code and tidy the column types."""
    query = (
        "SELECT retrocession_no, offshore_ref, lien_flag, approved_flag, quantity, priority "
        "FROM qnm.offshore_retrocession WHERE status_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_offshore_retrocession_period_4: %d rows', len(frame))
    return frame


def is_offshore_retrocession_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore retrocession reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_retrocession_period_5(conn, broker_ref: str) -> pd.DataFrame:
    """Read the offshore retrocession rows for one broker ref and tidy the column types."""
    query = (
        "SELECT retrocession_no, offshore_ref, lien_flag, approved_flag, quantity, priority "
        "FROM qnm.offshore_retrocession WHERE broker_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_offshore_retrocession_period_5: %d rows', len(frame))
    return frame



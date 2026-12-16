"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_hold_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine hold enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_hold_delta(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the marine hold rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT hold_no, marine_ref, peril_code, surveyor_ref, cancelled_flag, port_of_discharge "
        "FROM qnm.marine_hold WHERE treaty_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_marine_hold_delta: %d rows', len(frame))
    return frame


def load_marine_hold_open(conn, created_by: str) -> pd.DataFrame:
    """Read the marine hold rows for one created by and tidy the column types."""
    query = (
        "SELECT hold_no, marine_ref, peril_code, surveyor_ref, cancelled_flag, port_of_discharge "
        "FROM qnm.marine_hold WHERE created_by = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_marine_hold_open: %d rows', len(frame))
    return frame


def load_marine_hold_open_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the marine hold rows for one effective date and tidy the column types."""
    query = (
        "SELECT hold_no, marine_ref, peril_code, surveyor_ref, cancelled_flag, port_of_discharge "
        "FROM qnm.marine_hold WHERE effective_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    log.info('load_marine_hold_open_2: %d rows', len(frame))
    return frame


def load_marine_hold_period(conn, expiry_date: date) -> pd.DataFrame:
    """Read the marine hold rows for one expiry date and tidy the column types."""
    query = (
        "SELECT hold_no, marine_ref, peril_code, surveyor_ref, cancelled_flag, port_of_discharge "
        "FROM qnm.marine_hold WHERE expiry_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    log.info('load_marine_hold_period: %d rows', len(frame))
    return frame


def is_marine_hold_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine hold loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_hold_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine hold posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_hold_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine hold extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_hold_daily(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the marine hold rows for one net amount and tidy the column types."""
    query = (
        "SELECT hold_no, marine_ref, peril_code, surveyor_ref, cancelled_flag, port_of_discharge "
        "FROM qnm.marine_hold WHERE net_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    log.info('load_marine_hold_daily: %d rows', len(frame))
    return frame


def load_marine_hold_daily_2(conn, hold_no: str) -> pd.DataFrame:
    """Read the marine hold rows for one hold no and tidy the column types."""
    query = (
        "SELECT hold_no, marine_ref, peril_code, surveyor_ref, cancelled_flag, port_of_discharge "
        "FROM qnm.marine_hold WHERE hold_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(hold_no,))
    log.info('load_marine_hold_daily_2: %d rows', len(frame))
    return frame


def is_marine_hold_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine hold allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_hold_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine hold re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_hold_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine hold reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



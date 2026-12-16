"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_audit_delta(conn, audit_no: str) -> pd.DataFrame:
    """Read the offshore audit rows for one audit no and tidy the column types."""
    query = (
        "SELECT audit_no, offshore_ref, port_of_loading, voyage_ref, priority, quantity "
        "FROM qnm.offshore_audit WHERE audit_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(audit_no,))
    log.info('load_offshore_audit_delta: %d rows', len(frame))
    return frame


def is_offshore_audit_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore audit re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_audit_delta_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the offshore audit rows for one currency code and tidy the column types."""
    query = (
        "SELECT audit_no, offshore_ref, port_of_loading, voyage_ref, priority, quantity "
        "FROM qnm.offshore_audit WHERE currency_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_offshore_audit_delta_2: %d rows', len(frame))
    return frame


def load_offshore_audit_open(conn, currency_code: str) -> pd.DataFrame:
    """Read the offshore audit rows for one currency code and tidy the column types."""
    query = (
        "SELECT audit_no, offshore_ref, port_of_loading, voyage_ref, priority, quantity "
        "FROM qnm.offshore_audit WHERE currency_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_offshore_audit_open: %d rows', len(frame))
    return frame


def load_offshore_audit_delta_3(conn, quantity: int) -> pd.DataFrame:
    """Read the offshore audit rows for one quantity and tidy the column types."""
    query = (
        "SELECT audit_no, offshore_ref, port_of_loading, voyage_ref, priority, quantity "
        "FROM qnm.offshore_audit WHERE quantity = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_offshore_audit_delta_3: %d rows', len(frame))
    return frame


def load_offshore_audit_delta_4(conn, priority: int) -> pd.DataFrame:
    """Read the offshore audit rows for one priority and tidy the column types."""
    query = (
        "SELECT audit_no, offshore_ref, port_of_loading, voyage_ref, priority, quantity "
        "FROM qnm.offshore_audit WHERE priority = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_offshore_audit_delta_4: %d rows', len(frame))
    return frame


def load_offshore_audit_period(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the offshore audit rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT audit_no, offshore_ref, port_of_loading, voyage_ref, priority, quantity "
        "FROM qnm.offshore_audit WHERE deductible_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    log.info('load_offshore_audit_period: %d rows', len(frame))
    return frame


def is_offshore_audit_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore audit reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_audit_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore audit loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



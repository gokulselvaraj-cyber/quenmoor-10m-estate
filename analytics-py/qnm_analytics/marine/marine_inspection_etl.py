"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_inspection_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine inspection reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_inspection_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine inspection reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_inspection_open(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine inspection rows for one marine ref and tidy the column types."""
    query = (
        "SELECT inspection_no, marine_ref, line_count, priority, contact_email, currency_code "
        "FROM qnm.marine_inspection WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    log.info('load_marine_inspection_open: %d rows', len(frame))
    return frame


def is_marine_inspection_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine inspection reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_inspection_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine inspection allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_inspection_delta(conn, contact_email: str) -> pd.DataFrame:
    """Read the marine inspection rows for one contact email and tidy the column types."""
    query = (
        "SELECT inspection_no, marine_ref, line_count, priority, contact_email, currency_code "
        "FROM qnm.marine_inspection WHERE contact_email = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_marine_inspection_delta: %d rows', len(frame))
    return frame


def load_marine_inspection_open_2(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine inspection rows for one marine ref and tidy the column types."""
    query = (
        "SELECT inspection_no, marine_ref, line_count, priority, contact_email, currency_code "
        "FROM qnm.marine_inspection WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    log.info('load_marine_inspection_open_2: %d rows', len(frame))
    return frame


def is_marine_inspection_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine inspection re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_inspection_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine inspection validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_inspection_delta_2(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine inspection rows for one marine ref and tidy the column types."""
    query = (
        "SELECT inspection_no, marine_ref, line_count, priority, contact_email, currency_code "
        "FROM qnm.marine_inspection WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    log.info('load_marine_inspection_delta_2: %d rows', len(frame))
    return frame


def is_marine_inspection_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine inspection re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_inspection_daily(conn, contact_email: str) -> pd.DataFrame:
    """Read the marine inspection rows for one contact email and tidy the column types."""
    query = (
        "SELECT inspection_no, marine_ref, line_count, priority, contact_email, currency_code "
        "FROM qnm.marine_inspection WHERE contact_email = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_marine_inspection_daily: %d rows', len(frame))
    return frame


def load_marine_inspection_daily_2(conn, inspection_no: str) -> pd.DataFrame:
    """Read the marine inspection rows for one inspection no and tidy the column types."""
    query = (
        "SELECT inspection_no, marine_ref, line_count, priority, contact_email, currency_code "
        "FROM qnm.marine_inspection WHERE inspection_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(inspection_no,))
    log.info('load_marine_inspection_daily_2: %d rows', len(frame))
    return frame



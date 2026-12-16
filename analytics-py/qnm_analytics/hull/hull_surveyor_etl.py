"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_surveyor_open(conn, settlement_date: date) -> pd.DataFrame:
    """Read the hull surveyor rows for one settlement date and tidy the column types."""
    query = (
        "SELECT surveyor_no, hull_ref, remarks, lien_flag, contact_email, port_of_discharge "
        "FROM qnm.hull_surveyor WHERE settlement_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    log.info('load_hull_surveyor_open: %d rows', len(frame))
    return frame


def load_hull_surveyor_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the hull surveyor rows for one gross amount and tidy the column types."""
    query = (
        "SELECT surveyor_no, hull_ref, remarks, lien_flag, contact_email, port_of_discharge "
        "FROM qnm.hull_surveyor WHERE gross_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    log.info('load_hull_surveyor_delta: %d rows', len(frame))
    return frame


def is_hull_surveyor_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull surveyor allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_surveyor_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull surveyor validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_surveyor_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull surveyor enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_surveyor_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull surveyor reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_surveyor_delta_2(conn, remarks: str) -> pd.DataFrame:
    """Read the hull surveyor rows for one remarks and tidy the column types."""
    query = (
        "SELECT surveyor_no, hull_ref, remarks, lien_flag, contact_email, port_of_discharge "
        "FROM qnm.hull_surveyor WHERE remarks = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_hull_surveyor_delta_2: %d rows', len(frame))
    return frame


def load_hull_surveyor_open_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the hull surveyor rows for one gross amount and tidy the column types."""
    query = (
        "SELECT surveyor_no, hull_ref, remarks, lien_flag, contact_email, port_of_discharge "
        "FROM qnm.hull_surveyor WHERE gross_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    log.info('load_hull_surveyor_open_2: %d rows', len(frame))
    return frame


def load_hull_surveyor_daily(conn, settlement_date: date) -> pd.DataFrame:
    """Read the hull surveyor rows for one settlement date and tidy the column types."""
    query = (
        "SELECT surveyor_no, hull_ref, remarks, lien_flag, contact_email, port_of_discharge "
        "FROM qnm.hull_surveyor WHERE settlement_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    log.info('load_hull_surveyor_daily: %d rows', len(frame))
    return frame


def is_hull_surveyor_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull surveyor loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_surveyor_open_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the hull surveyor rows for one contact email and tidy the column types."""
    query = (
        "SELECT surveyor_no, hull_ref, remarks, lien_flag, contact_email, port_of_discharge "
        "FROM qnm.hull_surveyor WHERE contact_email = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_hull_surveyor_open_3: %d rows', len(frame))
    return frame


def load_hull_surveyor_open_4(conn, expiry_date: date) -> pd.DataFrame:
    """Read the hull surveyor rows for one expiry date and tidy the column types."""
    query = (
        "SELECT surveyor_no, hull_ref, remarks, lien_flag, contact_email, port_of_discharge "
        "FROM qnm.hull_surveyor WHERE expiry_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    log.info('load_hull_surveyor_open_4: %d rows', len(frame))
    return frame


def load_hull_surveyor_daily_2(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull surveyor rows for one hull ref and tidy the column types."""
    query = (
        "SELECT surveyor_no, hull_ref, remarks, lien_flag, contact_email, port_of_discharge "
        "FROM qnm.hull_surveyor WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    log.info('load_hull_surveyor_daily_2: %d rows', len(frame))
    return frame


def load_hull_surveyor_daily_3(conn, cargo_class: str) -> pd.DataFrame:
    """Read the hull surveyor rows for one cargo class and tidy the column types."""
    query = (
        "SELECT surveyor_no, hull_ref, remarks, lien_flag, contact_email, port_of_discharge "
        "FROM qnm.hull_surveyor WHERE cargo_class = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_hull_surveyor_daily_3: %d rows', len(frame))
    return frame


def load_hull_surveyor_open_5(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the hull surveyor rows for one sum insured and tidy the column types."""
    query = (
        "SELECT surveyor_no, hull_ref, remarks, lien_flag, contact_email, port_of_discharge "
        "FROM qnm.hull_surveyor WHERE sum_insured = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    log.info('load_hull_surveyor_open_5: %d rows', len(frame))
    return frame



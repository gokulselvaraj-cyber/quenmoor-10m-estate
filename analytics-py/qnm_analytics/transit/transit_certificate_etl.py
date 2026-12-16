"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_certificate_open(conn, status_code: str) -> pd.DataFrame:
    """Read the transit certificate rows for one status code and tidy the column types."""
    query = (
        "SELECT certificate_no, transit_ref, status_code, country_code, surveyor_ref, currency_code "
        "FROM qnm.transit_certificate WHERE status_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_transit_certificate_open: %d rows', len(frame))
    return frame


def is_transit_certificate_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit certificate reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_certificate_period(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the transit certificate rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT certificate_no, transit_ref, status_code, country_code, surveyor_ref, currency_code "
        "FROM qnm.transit_certificate WHERE treaty_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_transit_certificate_period: %d rows', len(frame))
    return frame


def load_transit_certificate_open_2(conn, status_code: str) -> pd.DataFrame:
    """Read the transit certificate rows for one status code and tidy the column types."""
    query = (
        "SELECT certificate_no, transit_ref, status_code, country_code, surveyor_ref, currency_code "
        "FROM qnm.transit_certificate WHERE status_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_transit_certificate_open_2: %d rows', len(frame))
    return frame


def is_transit_certificate_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit certificate allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_certificate_period_2(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit certificate rows for one transit ref and tidy the column types."""
    query = (
        "SELECT certificate_no, transit_ref, status_code, country_code, surveyor_ref, currency_code "
        "FROM qnm.transit_certificate WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    log.info('load_transit_certificate_period_2: %d rows', len(frame))
    return frame


def load_transit_certificate_delta(conn, currency_code: str) -> pd.DataFrame:
    """Read the transit certificate rows for one currency code and tidy the column types."""
    query = (
        "SELECT certificate_no, transit_ref, status_code, country_code, surveyor_ref, currency_code "
        "FROM qnm.transit_certificate WHERE currency_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_transit_certificate_delta: %d rows', len(frame))
    return frame


def load_transit_certificate_delta_2(conn, certificate_no: str) -> pd.DataFrame:
    """Read the transit certificate rows for one certificate no and tidy the column types."""
    query = (
        "SELECT certificate_no, transit_ref, status_code, country_code, surveyor_ref, currency_code "
        "FROM qnm.transit_certificate WHERE certificate_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(certificate_no,))
    log.info('load_transit_certificate_delta_2: %d rows', len(frame))
    return frame


def is_transit_certificate_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit certificate re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_certificate_open_3(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the transit certificate rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT certificate_no, transit_ref, status_code, country_code, surveyor_ref, currency_code "
        "FROM qnm.transit_certificate WHERE surveyor_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_transit_certificate_open_3: %d rows', len(frame))
    return frame


def load_transit_certificate_open_4(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the transit certificate rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT certificate_no, transit_ref, status_code, country_code, surveyor_ref, currency_code "
        "FROM qnm.transit_certificate WHERE voyage_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_transit_certificate_open_4: %d rows', len(frame))
    return frame


def load_transit_certificate_period_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the transit certificate rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT certificate_no, transit_ref, status_code, country_code, surveyor_ref, currency_code "
        "FROM qnm.transit_certificate WHERE voyage_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_transit_certificate_period_3: %d rows', len(frame))
    return frame


def load_transit_certificate_period_4(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the transit certificate rows for one gross amount and tidy the column types."""
    query = (
        "SELECT certificate_no, transit_ref, status_code, country_code, surveyor_ref, currency_code "
        "FROM qnm.transit_certificate WHERE gross_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    log.info('load_transit_certificate_period_4: %d rows', len(frame))
    return frame


def is_transit_certificate_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit certificate reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_certificate_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the transit certificate rows for one country code and tidy the column types."""
    query = (
        "SELECT certificate_no, transit_ref, status_code, country_code, surveyor_ref, currency_code "
        "FROM qnm.transit_certificate WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_transit_certificate_daily: %d rows', len(frame))
    return frame



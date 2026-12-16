"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_endorsement_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit endorsement reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_endorsement_daily(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the transit endorsement rows for one tax amount and tidy the column types."""
    query = (
        "SELECT endorsement_no, transit_ref, status_code, contact_email, lien_flag, currency_code "
        "FROM qnm.transit_endorsement WHERE tax_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    log.info('load_transit_endorsement_daily: %d rows', len(frame))
    return frame


def load_transit_endorsement_open(conn, currency_code: str) -> pd.DataFrame:
    """Read the transit endorsement rows for one currency code and tidy the column types."""
    query = (
        "SELECT endorsement_no, transit_ref, status_code, contact_email, lien_flag, currency_code "
        "FROM qnm.transit_endorsement WHERE currency_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_transit_endorsement_open: %d rows', len(frame))
    return frame


def is_transit_endorsement_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit endorsement loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_endorsement_daily_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the transit endorsement rows for one currency code and tidy the column types."""
    query = (
        "SELECT endorsement_no, transit_ref, status_code, contact_email, lien_flag, currency_code "
        "FROM qnm.transit_endorsement WHERE currency_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_transit_endorsement_daily_2: %d rows', len(frame))
    return frame


def is_transit_endorsement_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit endorsement screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_endorsement_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit endorsement approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_endorsement_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit endorsement approves once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_endorsement_daily_3(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the transit endorsement rows for one net amount and tidy the column types."""
    query = (
        "SELECT endorsement_no, transit_ref, status_code, contact_email, lien_flag, currency_code "
        "FROM qnm.transit_endorsement WHERE net_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    log.info('load_transit_endorsement_daily_3: %d rows', len(frame))
    return frame


def is_transit_endorsement_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit endorsement re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_endorsement_open_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the transit endorsement rows for one tax amount and tidy the column types."""
    query = (
        "SELECT endorsement_no, transit_ref, status_code, contact_email, lien_flag, currency_code "
        "FROM qnm.transit_endorsement WHERE tax_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    log.info('load_transit_endorsement_open_2: %d rows', len(frame))
    return frame


def is_transit_endorsement_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit endorsement validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_endorsement_daily_4(conn, effective_date: date) -> pd.DataFrame:
    """Read the transit endorsement rows for one effective date and tidy the column types."""
    query = (
        "SELECT endorsement_no, transit_ref, status_code, contact_email, lien_flag, currency_code "
        "FROM qnm.transit_endorsement WHERE effective_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    log.info('load_transit_endorsement_daily_4: %d rows', len(frame))
    return frame


def load_transit_endorsement_open_3(conn, effective_date: date) -> pd.DataFrame:
    """Read the transit endorsement rows for one effective date and tidy the column types."""
    query = (
        "SELECT endorsement_no, transit_ref, status_code, contact_email, lien_flag, currency_code "
        "FROM qnm.transit_endorsement WHERE effective_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    log.info('load_transit_endorsement_open_3: %d rows', len(frame))
    return frame


def load_transit_endorsement_open_4(conn, currency_code: str) -> pd.DataFrame:
    """Read the transit endorsement rows for one currency code and tidy the column types."""
    query = (
        "SELECT endorsement_no, transit_ref, status_code, contact_email, lien_flag, currency_code "
        "FROM qnm.transit_endorsement WHERE currency_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_transit_endorsement_open_4: %d rows', len(frame))
    return frame


def is_transit_endorsement_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit endorsement allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_endorsement_delta(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the transit endorsement rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT endorsement_no, transit_ref, status_code, contact_email, lien_flag, currency_code "
        "FROM qnm.transit_endorsement WHERE voyage_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_transit_endorsement_delta: %d rows', len(frame))
    return frame



"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_referral_open(conn, country_code: str) -> pd.DataFrame:
    """Read the transit referral rows for one country code and tidy the column types."""
    query = (
        "SELECT referral_no, transit_ref, broker_ref, insured_name, line_count, settlement_date "
        "FROM qnm.transit_referral WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_referral_open: %d rows', len(frame))
    return frame


def is_transit_referral_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit referral posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_referral_delta(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the transit referral rows for one lien flag and tidy the column types."""
    query = (
        "SELECT referral_no, transit_ref, broker_ref, insured_name, line_count, settlement_date "
        "FROM qnm.transit_referral WHERE lien_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_referral_delta: %d rows', len(frame))
    return frame


def load_transit_referral_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the transit referral rows for one country code and tidy the column types."""
    query = (
        "SELECT referral_no, transit_ref, broker_ref, insured_name, line_count, settlement_date "
        "FROM qnm.transit_referral WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_referral_daily: %d rows', len(frame))
    return frame


def load_transit_referral_delta_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the transit referral rows for one lien flag and tidy the column types."""
    query = (
        "SELECT referral_no, transit_ref, broker_ref, insured_name, line_count, settlement_date "
        "FROM qnm.transit_referral WHERE lien_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_referral_delta_2: %d rows', len(frame))
    return frame


def load_transit_referral_daily_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the transit referral rows for one currency code and tidy the column types."""
    query = (
        "SELECT referral_no, transit_ref, broker_ref, insured_name, line_count, settlement_date "
        "FROM qnm.transit_referral WHERE currency_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_referral_daily_2: %d rows', len(frame))
    return frame


def load_transit_referral_period(conn, currency_code: str) -> pd.DataFrame:
    """Read the transit referral rows for one currency code and tidy the column types."""
    query = (
        "SELECT referral_no, transit_ref, broker_ref, insured_name, line_count, settlement_date "
        "FROM qnm.transit_referral WHERE currency_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_referral_period: %d rows', len(frame))
    return frame


def load_transit_referral_period_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the transit referral rows for one broker ref and tidy the column types."""
    query = (
        "SELECT referral_no, transit_ref, broker_ref, insured_name, line_count, settlement_date "
        "FROM qnm.transit_referral WHERE broker_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_referral_period_2: %d rows', len(frame))
    return frame


def is_transit_referral_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit referral reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_referral_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit referral flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_referral_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit referral approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_referral_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit referral extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_referral_open_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the transit referral rows for one lien flag and tidy the column types."""
    query = (
        "SELECT referral_no, transit_ref, broker_ref, insured_name, line_count, settlement_date "
        "FROM qnm.transit_referral WHERE lien_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_referral_open_2: %d rows', len(frame))
    return frame


def is_transit_referral_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit referral enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



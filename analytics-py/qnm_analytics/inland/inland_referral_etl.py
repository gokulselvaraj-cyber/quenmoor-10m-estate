"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_referral_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland referral archives for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_referral_period(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the inland referral rows for one gross amount and tidy the column types."""
    query = (
        "SELECT referral_no, inland_ref, vessel_name, voyage_ref, settlement_date, expiry_date "
        "FROM qnm.inland_referral WHERE gross_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_referral_period: %d rows', len(frame))
    return frame


def load_inland_referral_delta(conn, expiry_date: date) -> pd.DataFrame:
    """Read the inland referral rows for one expiry date and tidy the column types."""
    query = (
        "SELECT referral_no, inland_ref, vessel_name, voyage_ref, settlement_date, expiry_date "
        "FROM qnm.inland_referral WHERE expiry_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_referral_delta: %d rows', len(frame))
    return frame


def load_inland_referral_delta_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the inland referral rows for one expiry date and tidy the column types."""
    query = (
        "SELECT referral_no, inland_ref, vessel_name, voyage_ref, settlement_date, expiry_date "
        "FROM qnm.inland_referral WHERE expiry_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_referral_delta_2: %d rows', len(frame))
    return frame


def load_inland_referral_open(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the inland referral rows for one rate pct and tidy the column types."""
    query = (
        "SELECT referral_no, inland_ref, vessel_name, voyage_ref, settlement_date, expiry_date "
        "FROM qnm.inland_referral WHERE rate_pct = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_referral_open: %d rows', len(frame))
    return frame


def load_inland_referral_delta_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the inland referral rows for one settlement date and tidy the column types."""
    query = (
        "SELECT referral_no, inland_ref, vessel_name, voyage_ref, settlement_date, expiry_date "
        "FROM qnm.inland_referral WHERE settlement_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_referral_delta_3: %d rows', len(frame))
    return frame


def is_inland_referral_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland referral flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_referral_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland referral archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_referral_period_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the inland referral rows for one peril code and tidy the column types."""
    query = (
        "SELECT referral_no, inland_ref, vessel_name, voyage_ref, settlement_date, expiry_date "
        "FROM qnm.inland_referral WHERE peril_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_referral_period_2: %d rows', len(frame))
    return frame


def is_inland_referral_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland referral validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



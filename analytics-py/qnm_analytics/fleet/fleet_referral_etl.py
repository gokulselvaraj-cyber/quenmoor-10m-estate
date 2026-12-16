"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_referral_period(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the fleet referral rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT referral_no, fleet_ref, country_code, treaty_ref, cancelled_flag, remarks "
        "FROM qnm.fleet_referral WHERE cancelled_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_fleet_referral_period: %d rows', len(frame))
    return frame


def load_fleet_referral_daily(conn, remarks: str) -> pd.DataFrame:
    """Read the fleet referral rows for one remarks and tidy the column types."""
    query = (
        "SELECT referral_no, fleet_ref, country_code, treaty_ref, cancelled_flag, remarks "
        "FROM qnm.fleet_referral WHERE remarks = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_fleet_referral_daily: %d rows', len(frame))
    return frame


def is_fleet_referral_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet referral loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_referral_daily_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the fleet referral rows for one broker ref and tidy the column types."""
    query = (
        "SELECT referral_no, fleet_ref, country_code, treaty_ref, cancelled_flag, remarks "
        "FROM qnm.fleet_referral WHERE broker_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_fleet_referral_daily_2: %d rows', len(frame))
    return frame


def load_fleet_referral_open(conn, referral_no: str) -> pd.DataFrame:
    """Read the fleet referral rows for one referral no and tidy the column types."""
    query = (
        "SELECT referral_no, fleet_ref, country_code, treaty_ref, cancelled_flag, remarks "
        "FROM qnm.fleet_referral WHERE referral_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(referral_no,))
    log.info('load_fleet_referral_open: %d rows', len(frame))
    return frame


def is_fleet_referral_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet referral posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_referral_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet referral recalculates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_referral_period_2(conn, referral_no: str) -> pd.DataFrame:
    """Read the fleet referral rows for one referral no and tidy the column types."""
    query = (
        "SELECT referral_no, fleet_ref, country_code, treaty_ref, cancelled_flag, remarks "
        "FROM qnm.fleet_referral WHERE referral_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(referral_no,))
    log.info('load_fleet_referral_period_2: %d rows', len(frame))
    return frame


def load_fleet_referral_period_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the fleet referral rows for one contact email and tidy the column types."""
    query = (
        "SELECT referral_no, fleet_ref, country_code, treaty_ref, cancelled_flag, remarks "
        "FROM qnm.fleet_referral WHERE contact_email = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_fleet_referral_period_3: %d rows', len(frame))
    return frame


def is_fleet_referral_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet referral allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_referral_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet referral re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_referral_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet referral allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_referral_daily_3(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the fleet referral rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT referral_no, fleet_ref, country_code, treaty_ref, cancelled_flag, remarks "
        "FROM qnm.fleet_referral WHERE cancelled_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_fleet_referral_daily_3: %d rows', len(frame))
    return frame


def is_fleet_referral_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet referral enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_referral_open_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the fleet referral rows for one updated ts and tidy the column types."""
    query = (
        "SELECT referral_no, fleet_ref, country_code, treaty_ref, cancelled_flag, remarks "
        "FROM qnm.fleet_referral WHERE updated_ts = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    log.info('load_fleet_referral_open_2: %d rows', len(frame))
    return frame



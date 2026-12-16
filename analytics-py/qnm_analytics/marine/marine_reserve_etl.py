"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_reserve_period(conn, status_code: str) -> pd.DataFrame:
    """Read the marine reserve rows for one status code and tidy the column types."""
    query = (
        "SELECT reserve_no, marine_ref, vessel_name, status_code, reserve_amount, treaty_ref "
        "FROM qnm.marine_reserve WHERE status_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_marine_reserve_period: %d rows', len(frame))
    return frame


def load_marine_reserve_daily(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the marine reserve rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT reserve_no, marine_ref, vessel_name, status_code, reserve_amount, treaty_ref "
        "FROM qnm.marine_reserve WHERE reserve_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_marine_reserve_daily: %d rows', len(frame))
    return frame


def is_marine_reserve_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine reserve approves for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_reserve_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine reserve flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_reserve_delta(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine reserve rows for one marine ref and tidy the column types."""
    query = (
        "SELECT reserve_no, marine_ref, vessel_name, status_code, reserve_amount, treaty_ref "
        "FROM qnm.marine_reserve WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_marine_reserve_delta: %d rows', len(frame))
    return frame


def load_marine_reserve_delta_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the marine reserve rows for one rate pct and tidy the column types."""
    query = (
        "SELECT reserve_no, marine_ref, vessel_name, status_code, reserve_amount, treaty_ref "
        "FROM qnm.marine_reserve WHERE rate_pct = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_marine_reserve_delta_2: %d rows', len(frame))
    return frame


def is_marine_reserve_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine reserve allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_reserve_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine reserve reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_reserve_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine reserve flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_reserve_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine reserve screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_reserve_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine reserve flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_reserve_open(conn, vessel_name: str) -> pd.DataFrame:
    """Read the marine reserve rows for one vessel name and tidy the column types."""
    query = (
        "SELECT reserve_no, marine_ref, vessel_name, status_code, reserve_amount, treaty_ref "
        "FROM qnm.marine_reserve WHERE vessel_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_marine_reserve_open: %d rows', len(frame))
    return frame


def load_marine_reserve_delta_3(conn, vessel_name: str) -> pd.DataFrame:
    """Read the marine reserve rows for one vessel name and tidy the column types."""
    query = (
        "SELECT reserve_no, marine_ref, vessel_name, status_code, reserve_amount, treaty_ref "
        "FROM qnm.marine_reserve WHERE vessel_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_marine_reserve_delta_3: %d rows', len(frame))
    return frame


def is_marine_reserve_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine reserve enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_reserve_daily_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the marine reserve rows for one rate pct and tidy the column types."""
    query = (
        "SELECT reserve_no, marine_ref, vessel_name, status_code, reserve_amount, treaty_ref "
        "FROM qnm.marine_reserve WHERE rate_pct = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_marine_reserve_daily_2: %d rows', len(frame))
    return frame



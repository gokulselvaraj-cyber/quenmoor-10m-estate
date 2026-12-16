"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_exclusion_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit exclusion allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_exclusion_period(conn, priority: int) -> pd.DataFrame:
    """Read the transit exclusion rows for one priority and tidy the column types."""
    query = (
        "SELECT exclusion_no, transit_ref, status_code, quantity, deductible_amount, created_by "
        "FROM qnm.transit_exclusion WHERE priority = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_exclusion_period: %d rows', len(frame))
    return frame


def is_transit_exclusion_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit exclusion screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_exclusion_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit exclusion posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_exclusion_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit exclusion reports on once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_exclusion_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit exclusion flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_exclusion_daily(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the transit exclusion rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT exclusion_no, transit_ref, status_code, quantity, deductible_amount, created_by "
        "FROM qnm.transit_exclusion WHERE treaty_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_exclusion_daily: %d rows', len(frame))
    return frame



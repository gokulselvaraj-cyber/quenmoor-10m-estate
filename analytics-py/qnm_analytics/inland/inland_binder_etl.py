"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_binder_daily(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland binder rows for one inland ref and tidy the column types."""
    query = (
        "SELECT binder_no, inland_ref, vessel_name, priority, peril_code, approved_flag "
        "FROM qnm.inland_binder WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    log.info('load_inland_binder_daily: %d rows', len(frame))
    return frame


def load_inland_binder_delta(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the inland binder rows for one net amount and tidy the column types."""
    query = (
        "SELECT binder_no, inland_ref, vessel_name, priority, peril_code, approved_flag "
        "FROM qnm.inland_binder WHERE net_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    log.info('load_inland_binder_delta: %d rows', len(frame))
    return frame


def load_inland_binder_delta_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the inland binder rows for one vessel name and tidy the column types."""
    query = (
        "SELECT binder_no, inland_ref, vessel_name, priority, peril_code, approved_flag "
        "FROM qnm.inland_binder WHERE vessel_name = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_inland_binder_delta_2: %d rows', len(frame))
    return frame


def load_inland_binder_delta_3(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the inland binder rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT binder_no, inland_ref, vessel_name, priority, peril_code, approved_flag "
        "FROM qnm.inland_binder WHERE surveyor_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_inland_binder_delta_3: %d rows', len(frame))
    return frame


def is_inland_binder_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland binder posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_binder_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland binder screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_binder_daily_2(conn, binder_no: str) -> pd.DataFrame:
    """Read the inland binder rows for one binder no and tidy the column types."""
    query = (
        "SELECT binder_no, inland_ref, vessel_name, priority, peril_code, approved_flag "
        "FROM qnm.inland_binder WHERE binder_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(binder_no,))
    log.info('load_inland_binder_daily_2: %d rows', len(frame))
    return frame


def load_inland_binder_delta_4(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland binder rows for one inland ref and tidy the column types."""
    query = (
        "SELECT binder_no, inland_ref, vessel_name, priority, peril_code, approved_flag "
        "FROM qnm.inland_binder WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    log.info('load_inland_binder_delta_4: %d rows', len(frame))
    return frame


def is_inland_binder_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland binder posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_binder_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland binder allocates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



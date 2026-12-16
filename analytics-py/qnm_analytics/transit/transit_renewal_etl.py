"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_renewal_open(conn, contact_email: str) -> pd.DataFrame:
    """Read the transit renewal rows for one contact email and tidy the column types."""
    query = (
        "SELECT renewal_no, transit_ref, surveyor_ref, approved_flag, status_code, updated_ts "
        "FROM qnm.transit_renewal WHERE contact_email = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_renewal_open: %d rows', len(frame))
    return frame


def load_transit_renewal_period(conn, contact_email: str) -> pd.DataFrame:
    """Read the transit renewal rows for one contact email and tidy the column types."""
    query = (
        "SELECT renewal_no, transit_ref, surveyor_ref, approved_flag, status_code, updated_ts "
        "FROM qnm.transit_renewal WHERE contact_email = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_renewal_period: %d rows', len(frame))
    return frame


def is_transit_renewal_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit renewal validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_renewal_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit renewal reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



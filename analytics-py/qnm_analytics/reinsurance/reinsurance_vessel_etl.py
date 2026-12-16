"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_vessel_open(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance vessel rows for one tax amount and tidy the column types."""
    query = (
        "SELECT vessel_no, reinsurance_ref, updated_ts, gross_amount, country_code, broker_ref "
        "FROM qnm.reinsurance_vessel WHERE tax_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_vessel_open: %d rows', len(frame))
    return frame


def load_reinsurance_vessel_delta(conn, vessel_no: str) -> pd.DataFrame:
    """Read the reinsurance vessel rows for one vessel no and tidy the column types."""
    query = (
        "SELECT vessel_no, reinsurance_ref, updated_ts, gross_amount, country_code, broker_ref "
        "FROM qnm.reinsurance_vessel WHERE vessel_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_vessel_delta: %d rows', len(frame))
    return frame


def load_reinsurance_vessel_daily(conn, vessel_no: str) -> pd.DataFrame:
    """Read the reinsurance vessel rows for one vessel no and tidy the column types."""
    query = (
        "SELECT vessel_no, reinsurance_ref, updated_ts, gross_amount, country_code, broker_ref "
        "FROM qnm.reinsurance_vessel WHERE vessel_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_vessel_daily: %d rows', len(frame))
    return frame


def is_reinsurance_vessel_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance vessel reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_vessel_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance vessel reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_vessel_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance vessel recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_vessel_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance vessel posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_vessel_daily_2(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the reinsurance vessel rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT vessel_no, reinsurance_ref, updated_ts, gross_amount, country_code, broker_ref "
        "FROM qnm.reinsurance_vessel WHERE treaty_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_vessel_daily_2: %d rows', len(frame))
    return frame


def load_reinsurance_vessel_period(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance vessel rows for one gross amount and tidy the column types."""
    query = (
        "SELECT vessel_no, reinsurance_ref, updated_ts, gross_amount, country_code, broker_ref "
        "FROM qnm.reinsurance_vessel WHERE gross_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_vessel_period: %d rows', len(frame))
    return frame


def load_reinsurance_vessel_daily_3(conn, country_code: str) -> pd.DataFrame:
    """Read the reinsurance vessel rows for one country code and tidy the column types."""
    query = (
        "SELECT vessel_no, reinsurance_ref, updated_ts, gross_amount, country_code, broker_ref "
        "FROM qnm.reinsurance_vessel WHERE country_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_vessel_daily_3: %d rows', len(frame))
    return frame



"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_insured_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo insured reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_insured_period(conn, insured_no: str) -> pd.DataFrame:
    """Read the cargo insured rows for one insured no and tidy the column types."""
    query = (
        "SELECT insured_no, cargo_ref, updated_ts, country_code, vessel_name, broker_ref "
        "FROM qnm.cargo_insured WHERE insured_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_insured_period: %d rows', len(frame))
    return frame


def load_cargo_insured_period_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the cargo insured rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT insured_no, cargo_ref, updated_ts, country_code, vessel_name, broker_ref "
        "FROM qnm.cargo_insured WHERE surveyor_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_insured_period_2: %d rows', len(frame))
    return frame


def load_cargo_insured_daily(conn, expiry_date: date) -> pd.DataFrame:
    """Read the cargo insured rows for one expiry date and tidy the column types."""
    query = (
        "SELECT insured_no, cargo_ref, updated_ts, country_code, vessel_name, broker_ref "
        "FROM qnm.cargo_insured WHERE expiry_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_insured_daily: %d rows', len(frame))
    return frame


def load_cargo_insured_delta(conn, broker_ref: str) -> pd.DataFrame:
    """Read the cargo insured rows for one broker ref and tidy the column types."""
    query = (
        "SELECT insured_no, cargo_ref, updated_ts, country_code, vessel_name, broker_ref "
        "FROM qnm.cargo_insured WHERE broker_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_insured_delta: %d rows', len(frame))
    return frame


def is_cargo_insured_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo insured archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



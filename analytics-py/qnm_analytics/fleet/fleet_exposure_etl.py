"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_exposure_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet exposure reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_exposure_open(conn, insured_name: str) -> pd.DataFrame:
    """Read the fleet exposure rows for one insured name and tidy the column types."""
    query = (
        "SELECT exposure_no, fleet_ref, effective_date, settlement_date, insured_name, created_ts "
        "FROM qnm.fleet_exposure WHERE insured_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_exposure_open: %d rows', len(frame))
    return frame


def load_fleet_exposure_period(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the fleet exposure rows for one approved flag and tidy the column types."""
    query = (
        "SELECT exposure_no, fleet_ref, effective_date, settlement_date, insured_name, created_ts "
        "FROM qnm.fleet_exposure WHERE approved_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_exposure_period: %d rows', len(frame))
    return frame


def is_fleet_exposure_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet exposure recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_exposure_delta(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet exposure rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT exposure_no, fleet_ref, effective_date, settlement_date, insured_name, created_ts "
        "FROM qnm.fleet_exposure WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_exposure_delta: %d rows', len(frame))
    return frame


def is_fleet_exposure_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet exposure enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_exposure_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet exposure posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_exposure_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet exposure screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_exposure_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet exposure extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_exposure_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet exposure extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_exposure_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet exposure reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_exposure_daily(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the fleet exposure rows for one created ts and tidy the column types."""
    query = (
        "SELECT exposure_no, fleet_ref, effective_date, settlement_date, insured_name, created_ts "
        "FROM qnm.fleet_exposure WHERE created_ts = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_exposure_daily: %d rows', len(frame))
    return frame



"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_retrocession_period(conn, insured_name: str) -> pd.DataFrame:
    """Read the fleet retrocession rows for one insured name and tidy the column types."""
    query = (
        "SELECT retrocession_no, fleet_ref, country_code, effective_date, deductible_amount, insured_name "
        "FROM qnm.fleet_retrocession WHERE insured_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_retrocession_period: %d rows', len(frame))
    return frame


def load_fleet_retrocession_period_2(conn, remarks: str) -> pd.DataFrame:
    """Read the fleet retrocession rows for one remarks and tidy the column types."""
    query = (
        "SELECT retrocession_no, fleet_ref, country_code, effective_date, deductible_amount, insured_name "
        "FROM qnm.fleet_retrocession WHERE remarks = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_retrocession_period_2: %d rows', len(frame))
    return frame


def load_fleet_retrocession_delta(conn, effective_date: date) -> pd.DataFrame:
    """Read the fleet retrocession rows for one effective date and tidy the column types."""
    query = (
        "SELECT retrocession_no, fleet_ref, country_code, effective_date, deductible_amount, insured_name "
        "FROM qnm.fleet_retrocession WHERE effective_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_retrocession_delta: %d rows', len(frame))
    return frame


def load_fleet_retrocession_daily(conn, quantity: int) -> pd.DataFrame:
    """Read the fleet retrocession rows for one quantity and tidy the column types."""
    query = (
        "SELECT retrocession_no, fleet_ref, country_code, effective_date, deductible_amount, insured_name "
        "FROM qnm.fleet_retrocession WHERE quantity = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_retrocession_daily: %d rows', len(frame))
    return frame


def load_fleet_retrocession_daily_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the fleet retrocession rows for one insured name and tidy the column types."""
    query = (
        "SELECT retrocession_no, fleet_ref, country_code, effective_date, deductible_amount, insured_name "
        "FROM qnm.fleet_retrocession WHERE insured_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_retrocession_daily_2: %d rows', len(frame))
    return frame


def load_fleet_retrocession_period_3(conn, retrocession_no: str) -> pd.DataFrame:
    """Read the fleet retrocession rows for one retrocession no and tidy the column types."""
    query = (
        "SELECT retrocession_no, fleet_ref, country_code, effective_date, deductible_amount, insured_name "
        "FROM qnm.fleet_retrocession WHERE retrocession_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(retrocession_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_retrocession_period_3: %d rows', len(frame))
    return frame


def is_fleet_retrocession_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet retrocession posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



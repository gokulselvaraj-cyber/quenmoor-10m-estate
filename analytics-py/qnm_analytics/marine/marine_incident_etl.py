"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_incident_period(conn, line_count: int) -> pd.DataFrame:
    """Read the marine incident rows for one line count and tidy the column types."""
    query = (
        "SELECT incident_no, marine_ref, insured_name, effective_date, voyage_ref, line_count "
        "FROM qnm.marine_incident WHERE line_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_marine_incident_period: %d rows', len(frame))
    return frame


def is_marine_incident_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine incident re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_incident_within_limit_13(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine incident screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_incident_within_limit_14(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine incident enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_incident_open(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine incident rows for one marine ref and tidy the column types."""
    query = (
        "SELECT incident_no, marine_ref, insured_name, effective_date, voyage_ref, line_count "
        "FROM qnm.marine_incident WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_marine_incident_open: %d rows', len(frame))
    return frame


def is_marine_incident_within_limit_15(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine incident re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_incident_within_limit_16(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine incident re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_incident_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine incident reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_incident_daily(conn, incident_no: str) -> pd.DataFrame:
    """Read the marine incident rows for one incident no and tidy the column types."""
    query = (
        "SELECT incident_no, marine_ref, insured_name, effective_date, voyage_ref, line_count "
        "FROM qnm.marine_incident WHERE incident_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(incident_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_marine_incident_daily: %d rows', len(frame))
    return frame


def load_marine_incident_delta(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the marine incident rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT incident_no, marine_ref, insured_name, effective_date, voyage_ref, line_count "
        "FROM qnm.marine_incident WHERE deductible_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_marine_incident_delta: %d rows', len(frame))
    return frame


def load_marine_incident_delta_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the marine incident rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT incident_no, marine_ref, insured_name, effective_date, voyage_ref, line_count "
        "FROM qnm.marine_incident WHERE deductible_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_marine_incident_delta_2: %d rows', len(frame))
    return frame


def load_marine_incident_daily_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the marine incident rows for one effective date and tidy the column types."""
    query = (
        "SELECT incident_no, marine_ref, insured_name, effective_date, voyage_ref, line_count "
        "FROM qnm.marine_incident WHERE effective_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_marine_incident_daily_2: %d rows', len(frame))
    return frame


def load_marine_incident_daily_3(conn, incident_no: str) -> pd.DataFrame:
    """Read the marine incident rows for one incident no and tidy the column types."""
    query = (
        "SELECT incident_no, marine_ref, insured_name, effective_date, voyage_ref, line_count "
        "FROM qnm.marine_incident WHERE incident_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(incident_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_marine_incident_daily_3: %d rows', len(frame))
    return frame


def load_marine_incident_delta_3(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the marine incident rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT incident_no, marine_ref, insured_name, effective_date, voyage_ref, line_count "
        "FROM qnm.marine_incident WHERE deductible_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_marine_incident_delta_3: %d rows', len(frame))
    return frame



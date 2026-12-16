"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_insured_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland insured reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_insured_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland insured enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_insured_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland insured reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_insured_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland insured approves for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_insured_daily(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the inland insured rows for one tax amount and tidy the column types."""
    query = (
        "SELECT insured_no, inland_ref, priority, settlement_date, created_ts, approved_flag "
        "FROM qnm.inland_insured WHERE tax_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_inland_insured_daily: %d rows', len(frame))
    return frame


def load_inland_insured_open(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the inland insured rows for one tax amount and tidy the column types."""
    query = (
        "SELECT insured_no, inland_ref, priority, settlement_date, created_ts, approved_flag "
        "FROM qnm.inland_insured WHERE tax_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_inland_insured_open: %d rows', len(frame))
    return frame


def load_inland_insured_delta(conn, insured_no: str) -> pd.DataFrame:
    """Read the inland insured rows for one insured no and tidy the column types."""
    query = (
        "SELECT insured_no, inland_ref, priority, settlement_date, created_ts, approved_flag "
        "FROM qnm.inland_insured WHERE insured_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_inland_insured_delta: %d rows', len(frame))
    return frame



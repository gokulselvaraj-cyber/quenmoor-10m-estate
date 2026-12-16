"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_commission_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance commission re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_commission_delta(conn, settlement_date: date) -> pd.DataFrame:
    """Read the reinsurance commission rows for one settlement date and tidy the column types."""
    query = (
        "SELECT commission_no, reinsurance_ref, rate_pct, created_by, settlement_date, created_ts "
        "FROM qnm.reinsurance_commission WHERE settlement_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_commission_delta: %d rows', len(frame))
    return frame


def load_reinsurance_commission_delta_2(conn, commission_no: str) -> pd.DataFrame:
    """Read the reinsurance commission rows for one commission no and tidy the column types."""
    query = (
        "SELECT commission_no, reinsurance_ref, rate_pct, created_by, settlement_date, created_ts "
        "FROM qnm.reinsurance_commission WHERE commission_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(commission_no,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_commission_delta_2: %d rows', len(frame))
    return frame


def is_reinsurance_commission_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance commission reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_commission_delta_3(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance commission rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT commission_no, reinsurance_ref, rate_pct, created_by, settlement_date, created_ts "
        "FROM qnm.reinsurance_commission WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_commission_delta_3: %d rows', len(frame))
    return frame


def load_reinsurance_commission_period(conn, currency_code: str) -> pd.DataFrame:
    """Read the reinsurance commission rows for one currency code and tidy the column types."""
    query = (
        "SELECT commission_no, reinsurance_ref, rate_pct, created_by, settlement_date, created_ts "
        "FROM qnm.reinsurance_commission WHERE currency_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_commission_period: %d rows', len(frame))
    return frame


def is_reinsurance_commission_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance commission reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_commission_open(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the reinsurance commission rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT commission_no, reinsurance_ref, rate_pct, created_by, settlement_date, created_ts "
        "FROM qnm.reinsurance_commission WHERE treaty_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_commission_open: %d rows', len(frame))
    return frame


def is_reinsurance_commission_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance commission archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_commission_daily(conn, created_by: str) -> pd.DataFrame:
    """Read the reinsurance commission rows for one created by and tidy the column types."""
    query = (
        "SELECT commission_no, reinsurance_ref, rate_pct, created_by, settlement_date, created_ts "
        "FROM qnm.reinsurance_commission WHERE created_by = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_commission_daily: %d rows', len(frame))
    return frame



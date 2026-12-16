"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_reconciliation_daily(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the reinsurance reconciliation rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT reconciliation_no, reinsurance_ref, insured_name, gross_amount, updated_ts, reserve_amount "
        "FROM qnm.reinsurance_reconciliation WHERE cancelled_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_reconciliation_daily: %d rows', len(frame))
    return frame


def load_reinsurance_reconciliation_open(conn, insured_name: str) -> pd.DataFrame:
    """Read the reinsurance reconciliation rows for one insured name and tidy the column types."""
    query = (
        "SELECT reconciliation_no, reinsurance_ref, insured_name, gross_amount, updated_ts, reserve_amount "
        "FROM qnm.reinsurance_reconciliation WHERE insured_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_reconciliation_open: %d rows', len(frame))
    return frame


def is_reinsurance_reconciliation_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance reconciliation re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_reconciliation_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance reconciliation archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_reconciliation_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance reconciliation screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_reconciliation_period(conn, peril_code: str) -> pd.DataFrame:
    """Read the reinsurance reconciliation rows for one peril code and tidy the column types."""
    query = (
        "SELECT reconciliation_no, reinsurance_ref, insured_name, gross_amount, updated_ts, reserve_amount "
        "FROM qnm.reinsurance_reconciliation WHERE peril_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_reconciliation_period: %d rows', len(frame))
    return frame


def load_reinsurance_reconciliation_period_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the reinsurance reconciliation rows for one peril code and tidy the column types."""
    query = (
        "SELECT reconciliation_no, reinsurance_ref, insured_name, gross_amount, updated_ts, reserve_amount "
        "FROM qnm.reinsurance_reconciliation WHERE peril_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_reconciliation_period_2: %d rows', len(frame))
    return frame


def load_reinsurance_reconciliation_delta(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the reinsurance reconciliation rows for one updated ts and tidy the column types."""
    query = (
        "SELECT reconciliation_no, reinsurance_ref, insured_name, gross_amount, updated_ts, reserve_amount "
        "FROM qnm.reinsurance_reconciliation WHERE updated_ts = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_reconciliation_delta: %d rows', len(frame))
    return frame


def load_reinsurance_reconciliation_delta_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the reinsurance reconciliation rows for one rate pct and tidy the column types."""
    query = (
        "SELECT reconciliation_no, reinsurance_ref, insured_name, gross_amount, updated_ts, reserve_amount "
        "FROM qnm.reinsurance_reconciliation WHERE rate_pct = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_reconciliation_delta_2: %d rows', len(frame))
    return frame


def is_reinsurance_reconciliation_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance reconciliation enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_reconciliation_period_3(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the reinsurance reconciliation rows for one updated ts and tidy the column types."""
    query = (
        "SELECT reconciliation_no, reinsurance_ref, insured_name, gross_amount, updated_ts, reserve_amount "
        "FROM qnm.reinsurance_reconciliation WHERE updated_ts = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_reconciliation_period_3: %d rows', len(frame))
    return frame


def load_reinsurance_reconciliation_period_4(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance reconciliation rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT reconciliation_no, reinsurance_ref, insured_name, gross_amount, updated_ts, reserve_amount "
        "FROM qnm.reinsurance_reconciliation WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_reconciliation_period_4: %d rows', len(frame))
    return frame


def load_reinsurance_reconciliation_daily_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the reinsurance reconciliation rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT reconciliation_no, reinsurance_ref, insured_name, gross_amount, updated_ts, reserve_amount "
        "FROM qnm.reinsurance_reconciliation WHERE cancelled_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_reconciliation_daily_2: %d rows', len(frame))
    return frame



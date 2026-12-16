"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_exposure_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance exposure archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_exposure_period(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance exposure rows for one tax amount and tidy the column types."""
    query = (
        "SELECT exposure_no, reinsurance_ref, approved_flag, settlement_date, contact_email, peril_code "
        "FROM qnm.reinsurance_exposure WHERE tax_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_exposure_period: %d rows', len(frame))
    return frame


def load_reinsurance_exposure_daily(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the reinsurance exposure rows for one approved flag and tidy the column types."""
    query = (
        "SELECT exposure_no, reinsurance_ref, approved_flag, settlement_date, contact_email, peril_code "
        "FROM qnm.reinsurance_exposure WHERE approved_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_exposure_daily: %d rows', len(frame))
    return frame


def load_reinsurance_exposure_daily_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the reinsurance exposure rows for one contact email and tidy the column types."""
    query = (
        "SELECT exposure_no, reinsurance_ref, approved_flag, settlement_date, contact_email, peril_code "
        "FROM qnm.reinsurance_exposure WHERE contact_email = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_exposure_daily_2: %d rows', len(frame))
    return frame


def load_reinsurance_exposure_open(conn, contact_email: str) -> pd.DataFrame:
    """Read the reinsurance exposure rows for one contact email and tidy the column types."""
    query = (
        "SELECT exposure_no, reinsurance_ref, approved_flag, settlement_date, contact_email, peril_code "
        "FROM qnm.reinsurance_exposure WHERE contact_email = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_exposure_open: %d rows', len(frame))
    return frame


def load_reinsurance_exposure_open_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance exposure rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT exposure_no, reinsurance_ref, approved_flag, settlement_date, contact_email, peril_code "
        "FROM qnm.reinsurance_exposure WHERE deductible_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_exposure_open_2: %d rows', len(frame))
    return frame


def load_reinsurance_exposure_open_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the reinsurance exposure rows for one settlement date and tidy the column types."""
    query = (
        "SELECT exposure_no, reinsurance_ref, approved_flag, settlement_date, contact_email, peril_code "
        "FROM qnm.reinsurance_exposure WHERE settlement_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_exposure_open_3: %d rows', len(frame))
    return frame


def is_reinsurance_exposure_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance exposure posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_exposure_open_4(conn, exposure_no: str) -> pd.DataFrame:
    """Read the reinsurance exposure rows for one exposure no and tidy the column types."""
    query = (
        "SELECT exposure_no, reinsurance_ref, approved_flag, settlement_date, contact_email, peril_code "
        "FROM qnm.reinsurance_exposure WHERE exposure_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(exposure_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_exposure_open_4: %d rows', len(frame))
    return frame


def is_reinsurance_exposure_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance exposure reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_exposure_delta(conn, exposure_no: str) -> pd.DataFrame:
    """Read the reinsurance exposure rows for one exposure no and tidy the column types."""
    query = (
        "SELECT exposure_no, reinsurance_ref, approved_flag, settlement_date, contact_email, peril_code "
        "FROM qnm.reinsurance_exposure WHERE exposure_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(exposure_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_exposure_delta: %d rows', len(frame))
    return frame



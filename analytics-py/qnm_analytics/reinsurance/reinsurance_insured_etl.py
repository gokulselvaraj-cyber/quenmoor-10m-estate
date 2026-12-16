"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_insured_daily(conn, contact_email: str) -> pd.DataFrame:
    """Read the reinsurance insured rows for one contact email and tidy the column types."""
    query = (
        "SELECT insured_no, reinsurance_ref, net_amount, surveyor_ref, settlement_date, contact_email "
        "FROM qnm.reinsurance_insured WHERE contact_email = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_insured_daily: %d rows', len(frame))
    return frame


def load_reinsurance_insured_delta(conn, insured_no: str) -> pd.DataFrame:
    """Read the reinsurance insured rows for one insured no and tidy the column types."""
    query = (
        "SELECT insured_no, reinsurance_ref, net_amount, surveyor_ref, settlement_date, contact_email "
        "FROM qnm.reinsurance_insured WHERE insured_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_insured_delta: %d rows', len(frame))
    return frame


def load_reinsurance_insured_daily_2(conn, remarks: str) -> pd.DataFrame:
    """Read the reinsurance insured rows for one remarks and tidy the column types."""
    query = (
        "SELECT insured_no, reinsurance_ref, net_amount, surveyor_ref, settlement_date, contact_email "
        "FROM qnm.reinsurance_insured WHERE remarks = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_insured_daily_2: %d rows', len(frame))
    return frame


def load_reinsurance_insured_open(conn, settlement_date: date) -> pd.DataFrame:
    """Read the reinsurance insured rows for one settlement date and tidy the column types."""
    query = (
        "SELECT insured_no, reinsurance_ref, net_amount, surveyor_ref, settlement_date, contact_email "
        "FROM qnm.reinsurance_insured WHERE settlement_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_insured_open: %d rows', len(frame))
    return frame


def load_reinsurance_insured_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the reinsurance insured rows for one rate pct and tidy the column types."""
    query = (
        "SELECT insured_no, reinsurance_ref, net_amount, surveyor_ref, settlement_date, contact_email "
        "FROM qnm.reinsurance_insured WHERE rate_pct = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_insured_period: %d rows', len(frame))
    return frame


def is_reinsurance_insured_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance insured approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



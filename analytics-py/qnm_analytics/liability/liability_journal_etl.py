"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_journal_period(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the liability journal rows for one net amount and tidy the column types."""
    query = (
        "SELECT journal_no, liability_ref, expiry_date, vessel_name, net_amount, contact_email "
        "FROM qnm.liability_journal WHERE net_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_liability_journal_period: %d rows', len(frame))
    return frame


def load_liability_journal_period_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the liability journal rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT journal_no, liability_ref, expiry_date, vessel_name, net_amount, contact_email "
        "FROM qnm.liability_journal WHERE deductible_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_liability_journal_period_2: %d rows', len(frame))
    return frame


def is_liability_journal_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability journal reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_journal_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability journal recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_journal_delta(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the liability journal rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT journal_no, liability_ref, expiry_date, vessel_name, net_amount, contact_email "
        "FROM qnm.liability_journal WHERE cancelled_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_liability_journal_delta: %d rows', len(frame))
    return frame


def load_liability_journal_open(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability journal rows for one liability ref and tidy the column types."""
    query = (
        "SELECT journal_no, liability_ref, expiry_date, vessel_name, net_amount, contact_email "
        "FROM qnm.liability_journal WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_liability_journal_open: %d rows', len(frame))
    return frame


def load_liability_journal_period_3(conn, journal_no: str) -> pd.DataFrame:
    """Read the liability journal rows for one journal no and tidy the column types."""
    query = (
        "SELECT journal_no, liability_ref, expiry_date, vessel_name, net_amount, contact_email "
        "FROM qnm.liability_journal WHERE journal_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(journal_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_liability_journal_period_3: %d rows', len(frame))
    return frame



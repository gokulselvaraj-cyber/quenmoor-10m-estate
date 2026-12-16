"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_retrocession_period(conn, retrocession_no: str) -> pd.DataFrame:
    """Read the reinsurance retrocession rows for one retrocession no and tidy the column types."""
    query = (
        "SELECT retrocession_no, reinsurance_ref, insured_name, net_amount, treaty_ref, broker_ref "
        "FROM qnm.reinsurance_retrocession WHERE retrocession_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(retrocession_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_retrocession_period: %d rows', len(frame))
    return frame


def load_reinsurance_retrocession_open(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance retrocession rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT retrocession_no, reinsurance_ref, insured_name, net_amount, treaty_ref, broker_ref "
        "FROM qnm.reinsurance_retrocession WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_retrocession_open: %d rows', len(frame))
    return frame


def load_reinsurance_retrocession_daily(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance retrocession rows for one net amount and tidy the column types."""
    query = (
        "SELECT retrocession_no, reinsurance_ref, insured_name, net_amount, treaty_ref, broker_ref "
        "FROM qnm.reinsurance_retrocession WHERE net_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_retrocession_daily: %d rows', len(frame))
    return frame


def load_reinsurance_retrocession_open_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the reinsurance retrocession rows for one sum insured and tidy the column types."""
    query = (
        "SELECT retrocession_no, reinsurance_ref, insured_name, net_amount, treaty_ref, broker_ref "
        "FROM qnm.reinsurance_retrocession WHERE sum_insured = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_retrocession_open_2: %d rows', len(frame))
    return frame


def is_reinsurance_retrocession_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance retrocession allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_retrocession_daily_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the reinsurance retrocession rows for one expiry date and tidy the column types."""
    query = (
        "SELECT retrocession_no, reinsurance_ref, insured_name, net_amount, treaty_ref, broker_ref "
        "FROM qnm.reinsurance_retrocession WHERE expiry_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_retrocession_daily_2: %d rows', len(frame))
    return frame


def load_reinsurance_retrocession_open_3(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance retrocession rows for one net amount and tidy the column types."""
    query = (
        "SELECT retrocession_no, reinsurance_ref, insured_name, net_amount, treaty_ref, broker_ref "
        "FROM qnm.reinsurance_retrocession WHERE net_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_retrocession_open_3: %d rows', len(frame))
    return frame


def is_reinsurance_retrocession_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance retrocession flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_retrocession_open_4(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance retrocession rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT retrocession_no, reinsurance_ref, insured_name, net_amount, treaty_ref, broker_ref "
        "FROM qnm.reinsurance_retrocession WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_retrocession_open_4: %d rows', len(frame))
    return frame


def load_reinsurance_retrocession_daily_3(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the reinsurance retrocession rows for one lien flag and tidy the column types."""
    query = (
        "SELECT retrocession_no, reinsurance_ref, insured_name, net_amount, treaty_ref, broker_ref "
        "FROM qnm.reinsurance_retrocession WHERE lien_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_retrocession_daily_3: %d rows', len(frame))
    return frame


def load_reinsurance_retrocession_period_2(conn, quantity: int) -> pd.DataFrame:
    """Read the reinsurance retrocession rows for one quantity and tidy the column types."""
    query = (
        "SELECT retrocession_no, reinsurance_ref, insured_name, net_amount, treaty_ref, broker_ref "
        "FROM qnm.reinsurance_retrocession WHERE quantity = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_retrocession_period_2: %d rows', len(frame))
    return frame


def is_reinsurance_retrocession_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance retrocession extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_retrocession_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance retrocession validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_retrocession_daily_4(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance retrocession rows for one net amount and tidy the column types."""
    query = (
        "SELECT retrocession_no, reinsurance_ref, insured_name, net_amount, treaty_ref, broker_ref "
        "FROM qnm.reinsurance_retrocession WHERE net_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_retrocession_daily_4: %d rows', len(frame))
    return frame



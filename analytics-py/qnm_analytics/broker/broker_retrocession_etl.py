"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_retrocession_open(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the broker retrocession rows for one lien flag and tidy the column types."""
    query = (
        "SELECT retrocession_no, broker_ref, surveyor_ref, sum_insured, contact_email, peril_code "
        "FROM qnm.broker_retrocession WHERE lien_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_retrocession_open: %d rows', len(frame))
    return frame


def load_broker_retrocession_open_2(conn, status_code: str) -> pd.DataFrame:
    """Read the broker retrocession rows for one status code and tidy the column types."""
    query = (
        "SELECT retrocession_no, broker_ref, surveyor_ref, sum_insured, contact_email, peril_code "
        "FROM qnm.broker_retrocession WHERE status_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_retrocession_open_2: %d rows', len(frame))
    return frame


def is_broker_retrocession_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker retrocession validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_retrocession_open_3(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker retrocession rows for one broker ref and tidy the column types."""
    query = (
        "SELECT retrocession_no, broker_ref, surveyor_ref, sum_insured, contact_email, peril_code "
        "FROM qnm.broker_retrocession WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_retrocession_open_3: %d rows', len(frame))
    return frame


def load_broker_retrocession_period(conn, expiry_date: date) -> pd.DataFrame:
    """Read the broker retrocession rows for one expiry date and tidy the column types."""
    query = (
        "SELECT retrocession_no, broker_ref, surveyor_ref, sum_insured, contact_email, peril_code "
        "FROM qnm.broker_retrocession WHERE expiry_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_retrocession_period: %d rows', len(frame))
    return frame


def load_broker_retrocession_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the broker retrocession rows for one country code and tidy the column types."""
    query = (
        "SELECT retrocession_no, broker_ref, surveyor_ref, sum_insured, contact_email, peril_code "
        "FROM qnm.broker_retrocession WHERE country_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_retrocession_daily: %d rows', len(frame))
    return frame


def is_broker_retrocession_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker retrocession reverses once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_retrocession_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker retrocession recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_retrocession_period_2(conn, country_code: str) -> pd.DataFrame:
    """Read the broker retrocession rows for one country code and tidy the column types."""
    query = (
        "SELECT retrocession_no, broker_ref, surveyor_ref, sum_insured, contact_email, peril_code "
        "FROM qnm.broker_retrocession WHERE country_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_retrocession_period_2: %d rows', len(frame))
    return frame


def is_broker_retrocession_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker retrocession extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_retrocession_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker retrocession reverses for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



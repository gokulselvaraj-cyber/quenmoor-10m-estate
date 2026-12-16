"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_broker_endorsement_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker endorsement screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_endorsement_open(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the broker endorsement rows for one gross amount and tidy the column types."""
    query = (
        "SELECT endorsement_no, broker_ref, effective_date, currency_code, gross_amount, created_ts "
        "FROM qnm.broker_endorsement WHERE gross_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_endorsement_open: %d rows', len(frame))
    return frame


def is_broker_endorsement_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker endorsement enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_endorsement_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker endorsement loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_endorsement_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker endorsement extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_endorsement_period(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the broker endorsement rows for one port of loading and tidy the column types."""
    query = (
        "SELECT endorsement_no, broker_ref, effective_date, currency_code, gross_amount, created_ts "
        "FROM qnm.broker_endorsement WHERE port_of_loading = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_endorsement_period: %d rows', len(frame))
    return frame


def load_broker_endorsement_delta(conn, quantity: int) -> pd.DataFrame:
    """Read the broker endorsement rows for one quantity and tidy the column types."""
    query = (
        "SELECT endorsement_no, broker_ref, effective_date, currency_code, gross_amount, created_ts "
        "FROM qnm.broker_endorsement WHERE quantity = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_endorsement_delta: %d rows', len(frame))
    return frame


def load_broker_endorsement_open_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the broker endorsement rows for one gross amount and tidy the column types."""
    query = (
        "SELECT endorsement_no, broker_ref, effective_date, currency_code, gross_amount, created_ts "
        "FROM qnm.broker_endorsement WHERE gross_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_endorsement_open_2: %d rows', len(frame))
    return frame


def is_broker_endorsement_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker endorsement recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_endorsement_daily(conn, endorsement_no: str) -> pd.DataFrame:
    """Read the broker endorsement rows for one endorsement no and tidy the column types."""
    query = (
        "SELECT endorsement_no, broker_ref, effective_date, currency_code, gross_amount, created_ts "
        "FROM qnm.broker_endorsement WHERE endorsement_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(endorsement_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_endorsement_daily: %d rows', len(frame))
    return frame



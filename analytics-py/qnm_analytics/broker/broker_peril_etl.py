"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_peril_open(conn, country_code: str) -> pd.DataFrame:
    """Read the broker peril rows for one country code and tidy the column types."""
    query = (
        "SELECT peril_no, broker_ref, expiry_date, port_of_discharge, approved_flag, contact_email "
        "FROM qnm.broker_peril WHERE country_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_peril_open: %d rows', len(frame))
    return frame


def is_broker_peril_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker peril loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_peril_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker peril reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_peril_period(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the broker peril rows for one tax amount and tidy the column types."""
    query = (
        "SELECT peril_no, broker_ref, expiry_date, port_of_discharge, approved_flag, contact_email "
        "FROM qnm.broker_peril WHERE tax_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_peril_period: %d rows', len(frame))
    return frame


def is_broker_peril_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker peril loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_peril_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker peril allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_peril_open_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the broker peril rows for one insured name and tidy the column types."""
    query = (
        "SELECT peril_no, broker_ref, expiry_date, port_of_discharge, approved_flag, contact_email "
        "FROM qnm.broker_peril WHERE insured_name = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_peril_open_2: %d rows', len(frame))
    return frame


def is_broker_peril_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker peril recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_peril_open_3(conn, peril_code: str) -> pd.DataFrame:
    """Read the broker peril rows for one peril code and tidy the column types."""
    query = (
        "SELECT peril_no, broker_ref, expiry_date, port_of_discharge, approved_flag, contact_email "
        "FROM qnm.broker_peril WHERE peril_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_peril_open_3: %d rows', len(frame))
    return frame


def is_broker_peril_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker peril reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_peril_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker peril reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_peril_daily(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the broker peril rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT peril_no, broker_ref, expiry_date, port_of_discharge, approved_flag, contact_email "
        "FROM qnm.broker_peril WHERE port_of_discharge = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_peril_daily: %d rows', len(frame))
    return frame


def load_broker_peril_period_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker peril rows for one broker ref and tidy the column types."""
    query = (
        "SELECT peril_no, broker_ref, expiry_date, port_of_discharge, approved_flag, contact_email "
        "FROM qnm.broker_peril WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_peril_period_2: %d rows', len(frame))
    return frame


def is_broker_peril_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker peril re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_peril_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker peril posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



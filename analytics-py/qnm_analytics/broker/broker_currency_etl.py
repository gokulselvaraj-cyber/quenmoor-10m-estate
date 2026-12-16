"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_broker_currency_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker currency loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_currency_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the broker currency rows for one gross amount and tidy the column types."""
    query = (
        "SELECT currency_no, broker_ref, settlement_date, net_amount, quantity, cargo_class "
        "FROM qnm.broker_currency WHERE gross_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_broker_currency_delta: %d rows', len(frame))
    return frame


def load_broker_currency_delta_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the broker currency rows for one tax amount and tidy the column types."""
    query = (
        "SELECT currency_no, broker_ref, settlement_date, net_amount, quantity, cargo_class "
        "FROM qnm.broker_currency WHERE tax_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_broker_currency_delta_2: %d rows', len(frame))
    return frame


def is_broker_currency_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker currency recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_currency_daily(conn, quantity: int) -> pd.DataFrame:
    """Read the broker currency rows for one quantity and tidy the column types."""
    query = (
        "SELECT currency_no, broker_ref, settlement_date, net_amount, quantity, cargo_class "
        "FROM qnm.broker_currency WHERE quantity = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_broker_currency_daily: %d rows', len(frame))
    return frame


def load_broker_currency_period(conn, currency_no: str) -> pd.DataFrame:
    """Read the broker currency rows for one currency no and tidy the column types."""
    query = (
        "SELECT currency_no, broker_ref, settlement_date, net_amount, quantity, cargo_class "
        "FROM qnm.broker_currency WHERE currency_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_broker_currency_period: %d rows', len(frame))
    return frame


def is_broker_currency_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker currency extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_currency_period_2(conn, currency_no: str) -> pd.DataFrame:
    """Read the broker currency rows for one currency no and tidy the column types."""
    query = (
        "SELECT currency_no, broker_ref, settlement_date, net_amount, quantity, cargo_class "
        "FROM qnm.broker_currency WHERE currency_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_broker_currency_period_2: %d rows', len(frame))
    return frame


def is_broker_currency_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker currency re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_currency_delta_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the broker currency rows for one settlement date and tidy the column types."""
    query = (
        "SELECT currency_no, broker_ref, settlement_date, net_amount, quantity, cargo_class "
        "FROM qnm.broker_currency WHERE settlement_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_broker_currency_delta_3: %d rows', len(frame))
    return frame



"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_tariff_delta(conn, quantity: int) -> pd.DataFrame:
    """Read the broker tariff rows for one quantity and tidy the column types."""
    query = (
        "SELECT tariff_no, broker_ref, reserve_amount, quantity, contact_email, container_count "
        "FROM qnm.broker_tariff WHERE quantity = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_tariff_delta: %d rows', len(frame))
    return frame


def is_broker_tariff_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker tariff re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_tariff_delta_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the broker tariff rows for one contact email and tidy the column types."""
    query = (
        "SELECT tariff_no, broker_ref, reserve_amount, quantity, contact_email, container_count "
        "FROM qnm.broker_tariff WHERE contact_email = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_tariff_delta_2: %d rows', len(frame))
    return frame


def load_broker_tariff_period(conn, priority: int) -> pd.DataFrame:
    """Read the broker tariff rows for one priority and tidy the column types."""
    query = (
        "SELECT tariff_no, broker_ref, reserve_amount, quantity, contact_email, container_count "
        "FROM qnm.broker_tariff WHERE priority = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_tariff_period: %d rows', len(frame))
    return frame


def load_broker_tariff_open(conn, contact_email: str) -> pd.DataFrame:
    """Read the broker tariff rows for one contact email and tidy the column types."""
    query = (
        "SELECT tariff_no, broker_ref, reserve_amount, quantity, contact_email, container_count "
        "FROM qnm.broker_tariff WHERE contact_email = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_tariff_open: %d rows', len(frame))
    return frame


def load_broker_tariff_period_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the broker tariff rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT tariff_no, broker_ref, reserve_amount, quantity, contact_email, container_count "
        "FROM qnm.broker_tariff WHERE port_of_discharge = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_tariff_period_2: %d rows', len(frame))
    return frame



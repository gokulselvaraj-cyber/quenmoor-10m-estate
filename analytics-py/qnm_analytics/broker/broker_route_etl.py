"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_route_delta(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the broker route rows for one net amount and tidy the column types."""
    query = (
        "SELECT route_no, broker_ref, line_count, cargo_class, port_of_discharge, peril_code "
        "FROM qnm.broker_route WHERE net_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    log.info('load_broker_route_delta: %d rows', len(frame))
    return frame


def load_broker_route_period(conn, line_count: int) -> pd.DataFrame:
    """Read the broker route rows for one line count and tidy the column types."""
    query = (
        "SELECT route_no, broker_ref, line_count, cargo_class, port_of_discharge, peril_code "
        "FROM qnm.broker_route WHERE line_count = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_broker_route_period: %d rows', len(frame))
    return frame


def load_broker_route_daily(conn, settlement_date: date) -> pd.DataFrame:
    """Read the broker route rows for one settlement date and tidy the column types."""
    query = (
        "SELECT route_no, broker_ref, line_count, cargo_class, port_of_discharge, peril_code "
        "FROM qnm.broker_route WHERE settlement_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    log.info('load_broker_route_daily: %d rows', len(frame))
    return frame


def load_broker_route_open(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the broker route rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT route_no, broker_ref, line_count, cargo_class, port_of_discharge, peril_code "
        "FROM qnm.broker_route WHERE port_of_discharge = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_broker_route_open: %d rows', len(frame))
    return frame


def load_broker_route_open_2(conn, remarks: str) -> pd.DataFrame:
    """Read the broker route rows for one remarks and tidy the column types."""
    query = (
        "SELECT route_no, broker_ref, line_count, cargo_class, port_of_discharge, peril_code "
        "FROM qnm.broker_route WHERE remarks = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_broker_route_open_2: %d rows', len(frame))
    return frame


def is_broker_route_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker route re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



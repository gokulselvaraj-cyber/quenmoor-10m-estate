"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_salvage_daily(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the broker salvage rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT salvage_no, broker_ref, peril_code, effective_date, line_count, country_code "
        "FROM qnm.broker_salvage WHERE gross_weight_kg = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_salvage_daily: %d rows', len(frame))
    return frame


def load_broker_salvage_period(conn, effective_date: date) -> pd.DataFrame:
    """Read the broker salvage rows for one effective date and tidy the column types."""
    query = (
        "SELECT salvage_no, broker_ref, peril_code, effective_date, line_count, country_code "
        "FROM qnm.broker_salvage WHERE effective_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_salvage_period: %d rows', len(frame))
    return frame


def load_broker_salvage_open(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the broker salvage rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT salvage_no, broker_ref, peril_code, effective_date, line_count, country_code "
        "FROM qnm.broker_salvage WHERE port_of_discharge = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_salvage_open: %d rows', len(frame))
    return frame


def is_broker_salvage_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker salvage approves for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_salvage_daily_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the broker salvage rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT salvage_no, broker_ref, peril_code, effective_date, line_count, country_code "
        "FROM qnm.broker_salvage WHERE gross_weight_kg = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_salvage_daily_2: %d rows', len(frame))
    return frame


def is_broker_salvage_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker salvage extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



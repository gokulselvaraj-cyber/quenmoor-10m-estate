"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_exposure_daily(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the broker exposure rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT exposure_no, broker_ref, remarks, cancelled_flag, surveyor_ref, port_of_discharge "
        "FROM qnm.broker_exposure WHERE gross_weight_kg = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    log.info('load_broker_exposure_daily: %d rows', len(frame))
    return frame


def load_broker_exposure_period(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the broker exposure rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT exposure_no, broker_ref, remarks, cancelled_flag, surveyor_ref, port_of_discharge "
        "FROM qnm.broker_exposure WHERE port_of_discharge = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_broker_exposure_period: %d rows', len(frame))
    return frame


def load_broker_exposure_delta(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker exposure rows for one broker ref and tidy the column types."""
    query = (
        "SELECT exposure_no, broker_ref, remarks, cancelled_flag, surveyor_ref, port_of_discharge "
        "FROM qnm.broker_exposure WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_broker_exposure_delta: %d rows', len(frame))
    return frame


def load_broker_exposure_open(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the broker exposure rows for one rate pct and tidy the column types."""
    query = (
        "SELECT exposure_no, broker_ref, remarks, cancelled_flag, surveyor_ref, port_of_discharge "
        "FROM qnm.broker_exposure WHERE rate_pct = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    log.info('load_broker_exposure_open: %d rows', len(frame))
    return frame


def load_broker_exposure_period_2(conn, remarks: str) -> pd.DataFrame:
    """Read the broker exposure rows for one remarks and tidy the column types."""
    query = (
        "SELECT exposure_no, broker_ref, remarks, cancelled_flag, surveyor_ref, port_of_discharge "
        "FROM qnm.broker_exposure WHERE remarks = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_broker_exposure_period_2: %d rows', len(frame))
    return frame


def load_broker_exposure_open_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the broker exposure rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT exposure_no, broker_ref, remarks, cancelled_flag, surveyor_ref, port_of_discharge "
        "FROM qnm.broker_exposure WHERE port_of_discharge = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_broker_exposure_open_2: %d rows', len(frame))
    return frame


def load_broker_exposure_delta_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker exposure rows for one broker ref and tidy the column types."""
    query = (
        "SELECT exposure_no, broker_ref, remarks, cancelled_flag, surveyor_ref, port_of_discharge "
        "FROM qnm.broker_exposure WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_broker_exposure_delta_2: %d rows', len(frame))
    return frame


def load_broker_exposure_daily_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the broker exposure rows for one currency code and tidy the column types."""
    query = (
        "SELECT exposure_no, broker_ref, remarks, cancelled_flag, surveyor_ref, port_of_discharge "
        "FROM qnm.broker_exposure WHERE currency_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_broker_exposure_daily_2: %d rows', len(frame))
    return frame


def is_broker_exposure_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker exposure extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_exposure_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker exposure flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



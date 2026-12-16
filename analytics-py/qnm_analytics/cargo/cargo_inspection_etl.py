"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_inspection_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo inspection reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_inspection_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo inspection flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_inspection_period(conn, quantity: int) -> pd.DataFrame:
    """Read the cargo inspection rows for one quantity and tidy the column types."""
    query = (
        "SELECT inspection_no, cargo_ref, cancelled_flag, port_of_discharge, vessel_name, currency_code "
        "FROM qnm.cargo_inspection WHERE quantity = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_cargo_inspection_period: %d rows', len(frame))
    return frame


def load_cargo_inspection_delta(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the cargo inspection rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT inspection_no, cargo_ref, cancelled_flag, port_of_discharge, vessel_name, currency_code "
        "FROM qnm.cargo_inspection WHERE surveyor_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_cargo_inspection_delta: %d rows', len(frame))
    return frame


def load_cargo_inspection_daily(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the cargo inspection rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT inspection_no, cargo_ref, cancelled_flag, port_of_discharge, vessel_name, currency_code "
        "FROM qnm.cargo_inspection WHERE deductible_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    log.info('load_cargo_inspection_daily: %d rows', len(frame))
    return frame


def load_cargo_inspection_period_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the cargo inspection rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT inspection_no, cargo_ref, cancelled_flag, port_of_discharge, vessel_name, currency_code "
        "FROM qnm.cargo_inspection WHERE port_of_discharge = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_cargo_inspection_period_2: %d rows', len(frame))
    return frame


def load_cargo_inspection_open(conn, currency_code: str) -> pd.DataFrame:
    """Read the cargo inspection rows for one currency code and tidy the column types."""
    query = (
        "SELECT inspection_no, cargo_ref, cancelled_flag, port_of_discharge, vessel_name, currency_code "
        "FROM qnm.cargo_inspection WHERE currency_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_cargo_inspection_open: %d rows', len(frame))
    return frame


def load_cargo_inspection_period_3(conn, currency_code: str) -> pd.DataFrame:
    """Read the cargo inspection rows for one currency code and tidy the column types."""
    query = (
        "SELECT inspection_no, cargo_ref, cancelled_flag, port_of_discharge, vessel_name, currency_code "
        "FROM qnm.cargo_inspection WHERE currency_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_cargo_inspection_period_3: %d rows', len(frame))
    return frame


def load_cargo_inspection_open_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the cargo inspection rows for one vessel name and tidy the column types."""
    query = (
        "SELECT inspection_no, cargo_ref, cancelled_flag, port_of_discharge, vessel_name, currency_code "
        "FROM qnm.cargo_inspection WHERE vessel_name = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_cargo_inspection_open_2: %d rows', len(frame))
    return frame



"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_document_period(conn, currency_code: str) -> pd.DataFrame:
    """Read the fleet document rows for one currency code and tidy the column types."""
    query = (
        "SELECT document_no, fleet_ref, line_count, surveyor_ref, vessel_name, port_of_discharge "
        "FROM qnm.fleet_document WHERE currency_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_fleet_document_period: %d rows', len(frame))
    return frame


def load_fleet_document_delta(conn, currency_code: str) -> pd.DataFrame:
    """Read the fleet document rows for one currency code and tidy the column types."""
    query = (
        "SELECT document_no, fleet_ref, line_count, surveyor_ref, vessel_name, port_of_discharge "
        "FROM qnm.fleet_document WHERE currency_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_fleet_document_delta: %d rows', len(frame))
    return frame


def is_fleet_document_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet document posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_document_daily(conn, settlement_date: date) -> pd.DataFrame:
    """Read the fleet document rows for one settlement date and tidy the column types."""
    query = (
        "SELECT document_no, fleet_ref, line_count, surveyor_ref, vessel_name, port_of_discharge "
        "FROM qnm.fleet_document WHERE settlement_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    log.info('load_fleet_document_daily: %d rows', len(frame))
    return frame


def load_fleet_document_delta_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the fleet document rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT document_no, fleet_ref, line_count, surveyor_ref, vessel_name, port_of_discharge "
        "FROM qnm.fleet_document WHERE deductible_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    log.info('load_fleet_document_delta_2: %d rows', len(frame))
    return frame


def load_fleet_document_period_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the fleet document rows for one settlement date and tidy the column types."""
    query = (
        "SELECT document_no, fleet_ref, line_count, surveyor_ref, vessel_name, port_of_discharge "
        "FROM qnm.fleet_document WHERE settlement_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    log.info('load_fleet_document_period_2: %d rows', len(frame))
    return frame


def load_fleet_document_open(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet document rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT document_no, fleet_ref, line_count, surveyor_ref, vessel_name, port_of_discharge "
        "FROM qnm.fleet_document WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    log.info('load_fleet_document_open: %d rows', len(frame))
    return frame


def is_fleet_document_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet document validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_document_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet document enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_document_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet document flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_document_period_3(conn, currency_code: str) -> pd.DataFrame:
    """Read the fleet document rows for one currency code and tidy the column types."""
    query = (
        "SELECT document_no, fleet_ref, line_count, surveyor_ref, vessel_name, port_of_discharge "
        "FROM qnm.fleet_document WHERE currency_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_fleet_document_period_3: %d rows', len(frame))
    return frame


def load_fleet_document_delta_3(conn, line_count: int) -> pd.DataFrame:
    """Read the fleet document rows for one line count and tidy the column types."""
    query = (
        "SELECT document_no, fleet_ref, line_count, surveyor_ref, vessel_name, port_of_discharge "
        "FROM qnm.fleet_document WHERE line_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_fleet_document_delta_3: %d rows', len(frame))
    return frame


def load_fleet_document_open_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the fleet document rows for one vessel name and tidy the column types."""
    query = (
        "SELECT document_no, fleet_ref, line_count, surveyor_ref, vessel_name, port_of_discharge "
        "FROM qnm.fleet_document WHERE vessel_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_fleet_document_open_2: %d rows', len(frame))
    return frame


def load_fleet_document_open_3(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the fleet document rows for one created ts and tidy the column types."""
    query = (
        "SELECT document_no, fleet_ref, line_count, surveyor_ref, vessel_name, port_of_discharge "
        "FROM qnm.fleet_document WHERE created_ts = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    log.info('load_fleet_document_open_3: %d rows', len(frame))
    return frame



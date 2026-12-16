"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_clause_delta(conn, vessel_name: str) -> pd.DataFrame:
    """Read the fleet clause rows for one vessel name and tidy the column types."""
    query = (
        "SELECT clause_no, fleet_ref, currency_code, insured_name, quantity, vessel_name "
        "FROM qnm.fleet_clause WHERE vessel_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_fleet_clause_delta: %d rows', len(frame))
    return frame


def load_fleet_clause_open(conn, currency_code: str) -> pd.DataFrame:
    """Read the fleet clause rows for one currency code and tidy the column types."""
    query = (
        "SELECT clause_no, fleet_ref, currency_code, insured_name, quantity, vessel_name "
        "FROM qnm.fleet_clause WHERE currency_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_fleet_clause_open: %d rows', len(frame))
    return frame


def load_fleet_clause_delta_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the fleet clause rows for one created ts and tidy the column types."""
    query = (
        "SELECT clause_no, fleet_ref, currency_code, insured_name, quantity, vessel_name "
        "FROM qnm.fleet_clause WHERE created_ts = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    log.info('load_fleet_clause_delta_2: %d rows', len(frame))
    return frame


def load_fleet_clause_period(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the fleet clause rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT clause_no, fleet_ref, currency_code, insured_name, quantity, vessel_name "
        "FROM qnm.fleet_clause WHERE cancelled_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_fleet_clause_period: %d rows', len(frame))
    return frame


def is_fleet_clause_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet clause loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_clause_delta_3(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet clause rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT clause_no, fleet_ref, currency_code, insured_name, quantity, vessel_name "
        "FROM qnm.fleet_clause WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    log.info('load_fleet_clause_delta_3: %d rows', len(frame))
    return frame


def is_fleet_clause_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet clause validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_clause_period_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the fleet clause rows for one vessel name and tidy the column types."""
    query = (
        "SELECT clause_no, fleet_ref, currency_code, insured_name, quantity, vessel_name "
        "FROM qnm.fleet_clause WHERE vessel_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_fleet_clause_period_2: %d rows', len(frame))
    return frame


def load_fleet_clause_period_3(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet clause rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT clause_no, fleet_ref, currency_code, insured_name, quantity, vessel_name "
        "FROM qnm.fleet_clause WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    log.info('load_fleet_clause_period_3: %d rows', len(frame))
    return frame


def load_fleet_clause_open_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the fleet clause rows for one vessel name and tidy the column types."""
    query = (
        "SELECT clause_no, fleet_ref, currency_code, insured_name, quantity, vessel_name "
        "FROM qnm.fleet_clause WHERE vessel_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_fleet_clause_open_2: %d rows', len(frame))
    return frame


def load_fleet_clause_period_4(conn, currency_code: str) -> pd.DataFrame:
    """Read the fleet clause rows for one currency code and tidy the column types."""
    query = (
        "SELECT clause_no, fleet_ref, currency_code, insured_name, quantity, vessel_name "
        "FROM qnm.fleet_clause WHERE currency_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_fleet_clause_period_4: %d rows', len(frame))
    return frame


def load_fleet_clause_period_5(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet clause rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT clause_no, fleet_ref, currency_code, insured_name, quantity, vessel_name "
        "FROM qnm.fleet_clause WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    log.info('load_fleet_clause_period_5: %d rows', len(frame))
    return frame


def load_fleet_clause_open_3(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the fleet clause rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT clause_no, fleet_ref, currency_code, insured_name, quantity, vessel_name "
        "FROM qnm.fleet_clause WHERE port_of_discharge = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_fleet_clause_open_3: %d rows', len(frame))
    return frame



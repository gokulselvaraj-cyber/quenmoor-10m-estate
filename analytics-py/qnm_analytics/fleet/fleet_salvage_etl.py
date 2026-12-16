"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_salvage_open(conn, insured_name: str) -> pd.DataFrame:
    """Read the fleet salvage rows for one insured name and tidy the column types."""
    query = (
        "SELECT salvage_no, fleet_ref, status_code, insured_name, port_of_discharge, lien_flag "
        "FROM qnm.fleet_salvage WHERE insured_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_fleet_salvage_open: %d rows', len(frame))
    return frame


def is_fleet_salvage_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet salvage allocates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_salvage_daily(conn, expiry_date: date) -> pd.DataFrame:
    """Read the fleet salvage rows for one expiry date and tidy the column types."""
    query = (
        "SELECT salvage_no, fleet_ref, status_code, insured_name, port_of_discharge, lien_flag "
        "FROM qnm.fleet_salvage WHERE expiry_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    log.info('load_fleet_salvage_daily: %d rows', len(frame))
    return frame


def load_fleet_salvage_period(conn, insured_name: str) -> pd.DataFrame:
    """Read the fleet salvage rows for one insured name and tidy the column types."""
    query = (
        "SELECT salvage_no, fleet_ref, status_code, insured_name, port_of_discharge, lien_flag "
        "FROM qnm.fleet_salvage WHERE insured_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_fleet_salvage_period: %d rows', len(frame))
    return frame


def is_fleet_salvage_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet salvage flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_salvage_period_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the fleet salvage rows for one peril code and tidy the column types."""
    query = (
        "SELECT salvage_no, fleet_ref, status_code, insured_name, port_of_discharge, lien_flag "
        "FROM qnm.fleet_salvage WHERE peril_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    log.info('load_fleet_salvage_period_2: %d rows', len(frame))
    return frame


def load_fleet_salvage_open_2(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet salvage rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT salvage_no, fleet_ref, status_code, insured_name, port_of_discharge, lien_flag "
        "FROM qnm.fleet_salvage WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    log.info('load_fleet_salvage_open_2: %d rows', len(frame))
    return frame


def is_fleet_salvage_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet salvage enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_salvage_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet salvage reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_salvage_delta(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet salvage rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT salvage_no, fleet_ref, status_code, insured_name, port_of_discharge, lien_flag "
        "FROM qnm.fleet_salvage WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    log.info('load_fleet_salvage_delta: %d rows', len(frame))
    return frame


def load_fleet_salvage_open_3(conn, peril_code: str) -> pd.DataFrame:
    """Read the fleet salvage rows for one peril code and tidy the column types."""
    query = (
        "SELECT salvage_no, fleet_ref, status_code, insured_name, port_of_discharge, lien_flag "
        "FROM qnm.fleet_salvage WHERE peril_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    log.info('load_fleet_salvage_open_3: %d rows', len(frame))
    return frame



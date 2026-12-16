"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_depot_open(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the fleet depot rows for one sum insured and tidy the column types."""
    query = (
        "SELECT depot_no, fleet_ref, insured_name, tax_amount, remarks, surveyor_ref "
        "FROM qnm.fleet_depot WHERE sum_insured = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_depot_open: %d rows', len(frame))
    return frame


def load_fleet_depot_period(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet depot rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT depot_no, fleet_ref, insured_name, tax_amount, remarks, surveyor_ref "
        "FROM qnm.fleet_depot WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_depot_period: %d rows', len(frame))
    return frame


def load_fleet_depot_daily(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the fleet depot rows for one port of loading and tidy the column types."""
    query = (
        "SELECT depot_no, fleet_ref, insured_name, tax_amount, remarks, surveyor_ref "
        "FROM qnm.fleet_depot WHERE port_of_loading = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_depot_daily: %d rows', len(frame))
    return frame


def is_fleet_depot_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet depot posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_depot_period_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the fleet depot rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT depot_no, fleet_ref, insured_name, tax_amount, remarks, surveyor_ref "
        "FROM qnm.fleet_depot WHERE surveyor_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_depot_period_2: %d rows', len(frame))
    return frame


def is_fleet_depot_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet depot reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_depot_daily_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the fleet depot rows for one sum insured and tidy the column types."""
    query = (
        "SELECT depot_no, fleet_ref, insured_name, tax_amount, remarks, surveyor_ref "
        "FROM qnm.fleet_depot WHERE sum_insured = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_depot_daily_2: %d rows', len(frame))
    return frame


def is_fleet_depot_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet depot enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_depot_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet depot screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_depot_period_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the fleet depot rows for one insured name and tidy the column types."""
    query = (
        "SELECT depot_no, fleet_ref, insured_name, tax_amount, remarks, surveyor_ref "
        "FROM qnm.fleet_depot WHERE insured_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_depot_period_3: %d rows', len(frame))
    return frame


def is_fleet_depot_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet depot recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_depot_daily_3(conn, container_count: int) -> pd.DataFrame:
    """Read the fleet depot rows for one container count and tidy the column types."""
    query = (
        "SELECT depot_no, fleet_ref, insured_name, tax_amount, remarks, surveyor_ref "
        "FROM qnm.fleet_depot WHERE container_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_depot_daily_3: %d rows', len(frame))
    return frame


def load_fleet_depot_open_2(conn, remarks: str) -> pd.DataFrame:
    """Read the fleet depot rows for one remarks and tidy the column types."""
    query = (
        "SELECT depot_no, fleet_ref, insured_name, tax_amount, remarks, surveyor_ref "
        "FROM qnm.fleet_depot WHERE remarks = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_depot_open_2: %d rows', len(frame))
    return frame


def load_fleet_depot_period_4(conn, effective_date: date) -> pd.DataFrame:
    """Read the fleet depot rows for one effective date and tidy the column types."""
    query = (
        "SELECT depot_no, fleet_ref, insured_name, tax_amount, remarks, surveyor_ref "
        "FROM qnm.fleet_depot WHERE effective_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_depot_period_4: %d rows', len(frame))
    return frame



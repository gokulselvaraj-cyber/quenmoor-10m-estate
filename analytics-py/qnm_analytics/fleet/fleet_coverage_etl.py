"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_coverage_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet coverage screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_coverage_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet coverage archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_coverage_open(conn, settlement_date: date) -> pd.DataFrame:
    """Read the fleet coverage rows for one settlement date and tidy the column types."""
    query = (
        "SELECT coverage_no, fleet_ref, lien_flag, settlement_date, port_of_loading, tax_amount "
        "FROM qnm.fleet_coverage WHERE settlement_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_coverage_open: %d rows', len(frame))
    return frame


def load_fleet_coverage_delta(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the fleet coverage rows for one tax amount and tidy the column types."""
    query = (
        "SELECT coverage_no, fleet_ref, lien_flag, settlement_date, port_of_loading, tax_amount "
        "FROM qnm.fleet_coverage WHERE tax_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_coverage_delta: %d rows', len(frame))
    return frame


def load_fleet_coverage_period(conn, priority: int) -> pd.DataFrame:
    """Read the fleet coverage rows for one priority and tidy the column types."""
    query = (
        "SELECT coverage_no, fleet_ref, lien_flag, settlement_date, port_of_loading, tax_amount "
        "FROM qnm.fleet_coverage WHERE priority = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_coverage_period: %d rows', len(frame))
    return frame


def load_fleet_coverage_daily(conn, remarks: str) -> pd.DataFrame:
    """Read the fleet coverage rows for one remarks and tidy the column types."""
    query = (
        "SELECT coverage_no, fleet_ref, lien_flag, settlement_date, port_of_loading, tax_amount "
        "FROM qnm.fleet_coverage WHERE remarks = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_coverage_daily: %d rows', len(frame))
    return frame


def is_fleet_coverage_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet coverage flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_coverage_open_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the fleet coverage rows for one port of loading and tidy the column types."""
    query = (
        "SELECT coverage_no, fleet_ref, lien_flag, settlement_date, port_of_loading, tax_amount "
        "FROM qnm.fleet_coverage WHERE port_of_loading = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_coverage_open_2: %d rows', len(frame))
    return frame


def is_fleet_coverage_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet coverage enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_coverage_delta_2(conn, priority: int) -> pd.DataFrame:
    """Read the fleet coverage rows for one priority and tidy the column types."""
    query = (
        "SELECT coverage_no, fleet_ref, lien_flag, settlement_date, port_of_loading, tax_amount "
        "FROM qnm.fleet_coverage WHERE priority = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_coverage_delta_2: %d rows', len(frame))
    return frame


def is_fleet_coverage_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet coverage re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_coverage_open_3(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the fleet coverage rows for one sum insured and tidy the column types."""
    query = (
        "SELECT coverage_no, fleet_ref, lien_flag, settlement_date, port_of_loading, tax_amount "
        "FROM qnm.fleet_coverage WHERE sum_insured = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_coverage_open_3: %d rows', len(frame))
    return frame



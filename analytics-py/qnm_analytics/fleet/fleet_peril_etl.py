"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_peril_period(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet peril rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT peril_no, fleet_ref, insured_name, peril_code, tax_amount, approved_flag "
        "FROM qnm.fleet_peril WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_peril_period: %d rows', len(frame))
    return frame


def is_fleet_peril_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet peril reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_peril_daily(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the fleet peril rows for one approved flag and tidy the column types."""
    query = (
        "SELECT peril_no, fleet_ref, insured_name, peril_code, tax_amount, approved_flag "
        "FROM qnm.fleet_peril WHERE approved_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_peril_daily: %d rows', len(frame))
    return frame


def load_fleet_peril_period_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the fleet peril rows for one sum insured and tidy the column types."""
    query = (
        "SELECT peril_no, fleet_ref, insured_name, peril_code, tax_amount, approved_flag "
        "FROM qnm.fleet_peril WHERE sum_insured = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_peril_period_2: %d rows', len(frame))
    return frame


def load_fleet_peril_period_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the fleet peril rows for one insured name and tidy the column types."""
    query = (
        "SELECT peril_no, fleet_ref, insured_name, peril_code, tax_amount, approved_flag "
        "FROM qnm.fleet_peril WHERE insured_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_peril_period_3: %d rows', len(frame))
    return frame


def load_fleet_peril_open(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet peril rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT peril_no, fleet_ref, insured_name, peril_code, tax_amount, approved_flag "
        "FROM qnm.fleet_peril WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_peril_open: %d rows', len(frame))
    return frame


def is_fleet_peril_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet peril posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_peril_daily_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the fleet peril rows for one peril code and tidy the column types."""
    query = (
        "SELECT peril_no, fleet_ref, insured_name, peril_code, tax_amount, approved_flag "
        "FROM qnm.fleet_peril WHERE peril_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_peril_daily_2: %d rows', len(frame))
    return frame



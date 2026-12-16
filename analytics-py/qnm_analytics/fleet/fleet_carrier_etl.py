"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_carrier_daily(conn, contact_email: str) -> pd.DataFrame:
    """Read the fleet carrier rows for one contact email and tidy the column types."""
    query = (
        "SELECT carrier_no, fleet_ref, sum_insured, contact_email, cancelled_flag, insured_name "
        "FROM qnm.fleet_carrier WHERE contact_email = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_carrier_daily: %d rows', len(frame))
    return frame


def load_fleet_carrier_delta(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the fleet carrier rows for one sum insured and tidy the column types."""
    query = (
        "SELECT carrier_no, fleet_ref, sum_insured, contact_email, cancelled_flag, insured_name "
        "FROM qnm.fleet_carrier WHERE sum_insured = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_carrier_delta: %d rows', len(frame))
    return frame


def load_fleet_carrier_period(conn, insured_name: str) -> pd.DataFrame:
    """Read the fleet carrier rows for one insured name and tidy the column types."""
    query = (
        "SELECT carrier_no, fleet_ref, sum_insured, contact_email, cancelled_flag, insured_name "
        "FROM qnm.fleet_carrier WHERE insured_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_carrier_period: %d rows', len(frame))
    return frame


def is_fleet_carrier_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet carrier reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_carrier_period_2(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet carrier rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT carrier_no, fleet_ref, sum_insured, contact_email, cancelled_flag, insured_name "
        "FROM qnm.fleet_carrier WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_carrier_period_2: %d rows', len(frame))
    return frame


def load_fleet_carrier_open(conn, quantity: int) -> pd.DataFrame:
    """Read the fleet carrier rows for one quantity and tidy the column types."""
    query = (
        "SELECT carrier_no, fleet_ref, sum_insured, contact_email, cancelled_flag, insured_name "
        "FROM qnm.fleet_carrier WHERE quantity = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_carrier_open: %d rows', len(frame))
    return frame


def load_fleet_carrier_period_3(conn, carrier_no: str) -> pd.DataFrame:
    """Read the fleet carrier rows for one carrier no and tidy the column types."""
    query = (
        "SELECT carrier_no, fleet_ref, sum_insured, contact_email, cancelled_flag, insured_name "
        "FROM qnm.fleet_carrier WHERE carrier_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(carrier_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_carrier_period_3: %d rows', len(frame))
    return frame


def load_fleet_carrier_daily_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the fleet carrier rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT carrier_no, fleet_ref, sum_insured, contact_email, cancelled_flag, insured_name "
        "FROM qnm.fleet_carrier WHERE cancelled_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_carrier_daily_2: %d rows', len(frame))
    return frame


def load_fleet_carrier_open_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the fleet carrier rows for one insured name and tidy the column types."""
    query = (
        "SELECT carrier_no, fleet_ref, sum_insured, contact_email, cancelled_flag, insured_name "
        "FROM qnm.fleet_carrier WHERE insured_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_carrier_open_2: %d rows', len(frame))
    return frame


def load_fleet_carrier_delta_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the fleet carrier rows for one insured name and tidy the column types."""
    query = (
        "SELECT carrier_no, fleet_ref, sum_insured, contact_email, cancelled_flag, insured_name "
        "FROM qnm.fleet_carrier WHERE insured_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_carrier_delta_2: %d rows', len(frame))
    return frame


def load_fleet_carrier_period_4(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the fleet carrier rows for one approved flag and tidy the column types."""
    query = (
        "SELECT carrier_no, fleet_ref, sum_insured, contact_email, cancelled_flag, insured_name "
        "FROM qnm.fleet_carrier WHERE approved_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_carrier_period_4: %d rows', len(frame))
    return frame


def load_fleet_carrier_period_5(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the fleet carrier rows for one approved flag and tidy the column types."""
    query = (
        "SELECT carrier_no, fleet_ref, sum_insured, contact_email, cancelled_flag, insured_name "
        "FROM qnm.fleet_carrier WHERE approved_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_carrier_period_5: %d rows', len(frame))
    return frame


def is_fleet_carrier_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet carrier archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_carrier_period_6(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet carrier rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT carrier_no, fleet_ref, sum_insured, contact_email, cancelled_flag, insured_name "
        "FROM qnm.fleet_carrier WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_carrier_period_6: %d rows', len(frame))
    return frame



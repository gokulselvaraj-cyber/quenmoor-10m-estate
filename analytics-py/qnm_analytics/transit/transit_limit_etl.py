"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_limit_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit limit reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_limit_period(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the transit limit rows for one approved flag and tidy the column types."""
    query = (
        "SELECT limit_no, transit_ref, settlement_date, sum_insured, treaty_ref, quantity "
        "FROM qnm.transit_limit WHERE approved_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_limit_period: %d rows', len(frame))
    return frame


def load_transit_limit_period_2(conn, limit_no: str) -> pd.DataFrame:
    """Read the transit limit rows for one limit no and tidy the column types."""
    query = (
        "SELECT limit_no, transit_ref, settlement_date, sum_insured, treaty_ref, quantity "
        "FROM qnm.transit_limit WHERE limit_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(limit_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_limit_period_2: %d rows', len(frame))
    return frame


def load_transit_limit_delta(conn, insured_name: str) -> pd.DataFrame:
    """Read the transit limit rows for one insured name and tidy the column types."""
    query = (
        "SELECT limit_no, transit_ref, settlement_date, sum_insured, treaty_ref, quantity "
        "FROM qnm.transit_limit WHERE insured_name = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_limit_delta: %d rows', len(frame))
    return frame


def is_transit_limit_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit limit re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_limit_period_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the transit limit rows for one settlement date and tidy the column types."""
    query = (
        "SELECT limit_no, transit_ref, settlement_date, sum_insured, treaty_ref, quantity "
        "FROM qnm.transit_limit WHERE settlement_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_limit_period_3: %d rows', len(frame))
    return frame



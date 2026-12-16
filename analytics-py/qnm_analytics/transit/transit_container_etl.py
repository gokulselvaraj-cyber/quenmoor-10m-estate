"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_container_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit container screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_container_open(conn, currency_code: str) -> pd.DataFrame:
    """Read the transit container rows for one currency code and tidy the column types."""
    query = (
        "SELECT container_no, transit_ref, net_amount, contact_email, lien_flag, vessel_name "
        "FROM qnm.transit_container WHERE currency_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_transit_container_open: %d rows', len(frame))
    return frame


def load_transit_container_delta(conn, currency_code: str) -> pd.DataFrame:
    """Read the transit container rows for one currency code and tidy the column types."""
    query = (
        "SELECT container_no, transit_ref, net_amount, contact_email, lien_flag, vessel_name "
        "FROM qnm.transit_container WHERE currency_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_transit_container_delta: %d rows', len(frame))
    return frame


def is_transit_container_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit container allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_container_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit container reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_container_delta_2(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit container rows for one transit ref and tidy the column types."""
    query = (
        "SELECT container_no, transit_ref, net_amount, contact_email, lien_flag, vessel_name "
        "FROM qnm.transit_container WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_transit_container_delta_2: %d rows', len(frame))
    return frame


def is_transit_container_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit container reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_container_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit container reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_container_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit container screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_container_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit container loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_container_open_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the transit container rows for one currency code and tidy the column types."""
    query = (
        "SELECT container_no, transit_ref, net_amount, contact_email, lien_flag, vessel_name "
        "FROM qnm.transit_container WHERE currency_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_transit_container_open_2: %d rows', len(frame))
    return frame



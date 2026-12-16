"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_condition_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance condition archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_condition_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance condition archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_condition_daily(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the reinsurance condition rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT condition_no, reinsurance_ref, port_of_loading, created_by, cancelled_flag, container_count "
        "FROM qnm.reinsurance_condition WHERE cancelled_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_reinsurance_condition_daily: %d rows', len(frame))
    return frame


def is_reinsurance_condition_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance condition enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_condition_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance condition allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_condition_period(conn, container_count: int) -> pd.DataFrame:
    """Read the reinsurance condition rows for one container count and tidy the column types."""
    query = (
        "SELECT condition_no, reinsurance_ref, port_of_loading, created_by, cancelled_flag, container_count "
        "FROM qnm.reinsurance_condition WHERE container_count = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_reinsurance_condition_period: %d rows', len(frame))
    return frame


def load_reinsurance_condition_period_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the reinsurance condition rows for one insured name and tidy the column types."""
    query = (
        "SELECT condition_no, reinsurance_ref, port_of_loading, created_by, cancelled_flag, container_count "
        "FROM qnm.reinsurance_condition WHERE insured_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_reinsurance_condition_period_2: %d rows', len(frame))
    return frame


def is_reinsurance_condition_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance condition enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_condition_open(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the reinsurance condition rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT condition_no, reinsurance_ref, port_of_loading, created_by, cancelled_flag, container_count "
        "FROM qnm.reinsurance_condition WHERE port_of_discharge = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_reinsurance_condition_open: %d rows', len(frame))
    return frame


def load_reinsurance_condition_daily_2(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance condition rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT condition_no, reinsurance_ref, port_of_loading, created_by, cancelled_flag, container_count "
        "FROM qnm.reinsurance_condition WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    log.info('load_reinsurance_condition_daily_2: %d rows', len(frame))
    return frame


def load_reinsurance_condition_open_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the reinsurance condition rows for one lien flag and tidy the column types."""
    query = (
        "SELECT condition_no, reinsurance_ref, port_of_loading, created_by, cancelled_flag, container_count "
        "FROM qnm.reinsurance_condition WHERE lien_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_reinsurance_condition_open_2: %d rows', len(frame))
    return frame


def is_reinsurance_condition_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance condition archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_condition_period_3(conn, created_by: str) -> pd.DataFrame:
    """Read the reinsurance condition rows for one created by and tidy the column types."""
    query = (
        "SELECT condition_no, reinsurance_ref, port_of_loading, created_by, cancelled_flag, container_count "
        "FROM qnm.reinsurance_condition WHERE created_by = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_reinsurance_condition_period_3: %d rows', len(frame))
    return frame



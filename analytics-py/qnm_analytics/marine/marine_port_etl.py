"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_port_period(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the marine port rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT port_no, marine_ref, treaty_ref, priority, container_count, insured_name "
        "FROM qnm.marine_port WHERE port_of_discharge = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_marine_port_period: %d rows', len(frame))
    return frame


def is_marine_port_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine port validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_port_daily(conn, insured_name: str) -> pd.DataFrame:
    """Read the marine port rows for one insured name and tidy the column types."""
    query = (
        "SELECT port_no, marine_ref, treaty_ref, priority, container_count, insured_name "
        "FROM qnm.marine_port WHERE insured_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_marine_port_daily: %d rows', len(frame))
    return frame


def load_marine_port_delta(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the marine port rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT port_no, marine_ref, treaty_ref, priority, container_count, insured_name "
        "FROM qnm.marine_port WHERE gross_weight_kg = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    log.info('load_marine_port_delta: %d rows', len(frame))
    return frame


def load_marine_port_delta_2(conn, priority: int) -> pd.DataFrame:
    """Read the marine port rows for one priority and tidy the column types."""
    query = (
        "SELECT port_no, marine_ref, treaty_ref, priority, container_count, insured_name "
        "FROM qnm.marine_port WHERE priority = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_marine_port_delta_2: %d rows', len(frame))
    return frame


def load_marine_port_period_2(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine port rows for one marine ref and tidy the column types."""
    query = (
        "SELECT port_no, marine_ref, treaty_ref, priority, container_count, insured_name "
        "FROM qnm.marine_port WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    log.info('load_marine_port_period_2: %d rows', len(frame))
    return frame


def load_marine_port_delta_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the marine port rows for one insured name and tidy the column types."""
    query = (
        "SELECT port_no, marine_ref, treaty_ref, priority, container_count, insured_name "
        "FROM qnm.marine_port WHERE insured_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_marine_port_delta_3: %d rows', len(frame))
    return frame


def load_marine_port_period_3(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the marine port rows for one net amount and tidy the column types."""
    query = (
        "SELECT port_no, marine_ref, treaty_ref, priority, container_count, insured_name "
        "FROM qnm.marine_port WHERE net_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    log.info('load_marine_port_period_3: %d rows', len(frame))
    return frame


def load_marine_port_open(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the marine port rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT port_no, marine_ref, treaty_ref, priority, container_count, insured_name "
        "FROM qnm.marine_port WHERE port_of_discharge = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_marine_port_open: %d rows', len(frame))
    return frame


def load_marine_port_period_4(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine port rows for one marine ref and tidy the column types."""
    query = (
        "SELECT port_no, marine_ref, treaty_ref, priority, container_count, insured_name "
        "FROM qnm.marine_port WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    log.info('load_marine_port_period_4: %d rows', len(frame))
    return frame


def load_marine_port_open_2(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine port rows for one marine ref and tidy the column types."""
    query = (
        "SELECT port_no, marine_ref, treaty_ref, priority, container_count, insured_name "
        "FROM qnm.marine_port WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    log.info('load_marine_port_open_2: %d rows', len(frame))
    return frame



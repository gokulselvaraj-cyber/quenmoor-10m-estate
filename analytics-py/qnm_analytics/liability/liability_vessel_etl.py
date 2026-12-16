"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_vessel_delta(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the liability vessel rows for one tax amount and tidy the column types."""
    query = (
        "SELECT vessel_no, liability_ref, vessel_name, status_code, created_by, port_of_discharge "
        "FROM qnm.liability_vessel WHERE tax_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    log.info('load_liability_vessel_delta: %d rows', len(frame))
    return frame


def is_liability_vessel_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability vessel re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_vessel_delta_2(conn, status_code: str) -> pd.DataFrame:
    """Read the liability vessel rows for one status code and tidy the column types."""
    query = (
        "SELECT vessel_no, liability_ref, vessel_name, status_code, created_by, port_of_discharge "
        "FROM qnm.liability_vessel WHERE status_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_liability_vessel_delta_2: %d rows', len(frame))
    return frame


def load_liability_vessel_period(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability vessel rows for one liability ref and tidy the column types."""
    query = (
        "SELECT vessel_no, liability_ref, vessel_name, status_code, created_by, port_of_discharge "
        "FROM qnm.liability_vessel WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    log.info('load_liability_vessel_period: %d rows', len(frame))
    return frame


def load_liability_vessel_period_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the liability vessel rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT vessel_no, liability_ref, vessel_name, status_code, created_by, port_of_discharge "
        "FROM qnm.liability_vessel WHERE port_of_discharge = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_liability_vessel_period_2: %d rows', len(frame))
    return frame


def is_liability_vessel_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability vessel recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')



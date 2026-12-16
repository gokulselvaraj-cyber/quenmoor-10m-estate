"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_incident_period(conn, created_by: str) -> pd.DataFrame:
    """Read the liability incident rows for one created by and tidy the column types."""
    query = (
        "SELECT incident_no, liability_ref, broker_ref, cargo_class, treaty_ref, settlement_date "
        "FROM qnm.liability_incident WHERE created_by = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_liability_incident_period: %d rows', len(frame))
    return frame


def load_liability_incident_open(conn, settlement_date: date) -> pd.DataFrame:
    """Read the liability incident rows for one settlement date and tidy the column types."""
    query = (
        "SELECT incident_no, liability_ref, broker_ref, cargo_class, treaty_ref, settlement_date "
        "FROM qnm.liability_incident WHERE settlement_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_liability_incident_open: %d rows', len(frame))
    return frame


def load_liability_incident_open_2(conn, incident_no: str) -> pd.DataFrame:
    """Read the liability incident rows for one incident no and tidy the column types."""
    query = (
        "SELECT incident_no, liability_ref, broker_ref, cargo_class, treaty_ref, settlement_date "
        "FROM qnm.liability_incident WHERE incident_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(incident_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_liability_incident_open_2: %d rows', len(frame))
    return frame


def is_liability_incident_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability incident reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_incident_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability incident flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_incident_open_3(conn, priority: int) -> pd.DataFrame:
    """Read the liability incident rows for one priority and tidy the column types."""
    query = (
        "SELECT incident_no, liability_ref, broker_ref, cargo_class, treaty_ref, settlement_date "
        "FROM qnm.liability_incident WHERE priority = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_liability_incident_open_3: %d rows', len(frame))
    return frame



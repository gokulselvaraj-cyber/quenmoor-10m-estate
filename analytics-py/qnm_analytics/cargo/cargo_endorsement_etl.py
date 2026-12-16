"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_endorsement_period(conn, endorsement_no: str) -> pd.DataFrame:
    """Read the cargo endorsement rows for one endorsement no and tidy the column types."""
    query = (
        "SELECT endorsement_no, cargo_ref, insured_name, net_amount, priority, cancelled_flag "
        "FROM qnm.cargo_endorsement WHERE endorsement_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(endorsement_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_cargo_endorsement_period: %d rows', len(frame))
    return frame


def load_cargo_endorsement_open(conn, endorsement_no: str) -> pd.DataFrame:
    """Read the cargo endorsement rows for one endorsement no and tidy the column types."""
    query = (
        "SELECT endorsement_no, cargo_ref, insured_name, net_amount, priority, cancelled_flag "
        "FROM qnm.cargo_endorsement WHERE endorsement_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(endorsement_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_cargo_endorsement_open: %d rows', len(frame))
    return frame


def is_cargo_endorsement_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo endorsement allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_endorsement_period_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the cargo endorsement rows for one net amount and tidy the column types."""
    query = (
        "SELECT endorsement_no, cargo_ref, insured_name, net_amount, priority, cancelled_flag "
        "FROM qnm.cargo_endorsement WHERE net_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_cargo_endorsement_period_2: %d rows', len(frame))
    return frame


def load_cargo_endorsement_open_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the cargo endorsement rows for one net amount and tidy the column types."""
    query = (
        "SELECT endorsement_no, cargo_ref, insured_name, net_amount, priority, cancelled_flag "
        "FROM qnm.cargo_endorsement WHERE net_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_cargo_endorsement_open_2: %d rows', len(frame))
    return frame



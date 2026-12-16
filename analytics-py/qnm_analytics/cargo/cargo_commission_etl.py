"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_commission_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo commission reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_commission_open(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the cargo commission rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT commission_no, cargo_ref, insured_name, expiry_date, vessel_name, peril_code "
        "FROM qnm.cargo_commission WHERE port_of_discharge = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_cargo_commission_open: %d rows', len(frame))
    return frame


def load_cargo_commission_period(conn, country_code: str) -> pd.DataFrame:
    """Read the cargo commission rows for one country code and tidy the column types."""
    query = (
        "SELECT commission_no, cargo_ref, insured_name, expiry_date, vessel_name, peril_code "
        "FROM qnm.cargo_commission WHERE country_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_cargo_commission_period: %d rows', len(frame))
    return frame


def load_cargo_commission_delta(conn, insured_name: str) -> pd.DataFrame:
    """Read the cargo commission rows for one insured name and tidy the column types."""
    query = (
        "SELECT commission_no, cargo_ref, insured_name, expiry_date, vessel_name, peril_code "
        "FROM qnm.cargo_commission WHERE insured_name = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_cargo_commission_delta: %d rows', len(frame))
    return frame



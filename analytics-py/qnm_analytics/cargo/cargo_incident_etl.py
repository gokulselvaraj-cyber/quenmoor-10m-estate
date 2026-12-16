"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_incident_daily(conn, contact_email: str) -> pd.DataFrame:
    """Read the cargo incident rows for one contact email and tidy the column types."""
    query = (
        "SELECT incident_no, cargo_ref, voyage_ref, approved_flag, contact_email, insured_name "
        "FROM qnm.cargo_incident WHERE contact_email = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_cargo_incident_daily: %d rows', len(frame))
    return frame


def load_cargo_incident_open(conn, broker_ref: str) -> pd.DataFrame:
    """Read the cargo incident rows for one broker ref and tidy the column types."""
    query = (
        "SELECT incident_no, cargo_ref, voyage_ref, approved_flag, contact_email, insured_name "
        "FROM qnm.cargo_incident WHERE broker_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_cargo_incident_open: %d rows', len(frame))
    return frame


def is_cargo_incident_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo incident reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_incident_open_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the cargo incident rows for one insured name and tidy the column types."""
    query = (
        "SELECT incident_no, cargo_ref, voyage_ref, approved_flag, contact_email, insured_name "
        "FROM qnm.cargo_incident WHERE insured_name = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_cargo_incident_open_2: %d rows', len(frame))
    return frame



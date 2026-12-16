"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_accumulation_period(conn, contact_email: str) -> pd.DataFrame:
    """Read the hull accumulation rows for one contact email and tidy the column types."""
    query = (
        "SELECT accumulation_no, hull_ref, insured_name, vessel_name, port_of_discharge, voyage_ref "
        "FROM qnm.hull_accumulation WHERE contact_email = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_hull_accumulation_period: %d rows', len(frame))
    return frame


def load_hull_accumulation_open(conn, accumulation_no: str) -> pd.DataFrame:
    """Read the hull accumulation rows for one accumulation no and tidy the column types."""
    query = (
        "SELECT accumulation_no, hull_ref, insured_name, vessel_name, port_of_discharge, voyage_ref "
        "FROM qnm.hull_accumulation WHERE accumulation_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(accumulation_no,))
    log.info('load_hull_accumulation_open: %d rows', len(frame))
    return frame


def load_hull_accumulation_delta(conn, vessel_name: str) -> pd.DataFrame:
    """Read the hull accumulation rows for one vessel name and tidy the column types."""
    query = (
        "SELECT accumulation_no, hull_ref, insured_name, vessel_name, port_of_discharge, voyage_ref "
        "FROM qnm.hull_accumulation WHERE vessel_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_hull_accumulation_delta: %d rows', len(frame))
    return frame


def is_hull_accumulation_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull accumulation recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_accumulation_open_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the hull accumulation rows for one contact email and tidy the column types."""
    query = (
        "SELECT accumulation_no, hull_ref, insured_name, vessel_name, port_of_discharge, voyage_ref "
        "FROM qnm.hull_accumulation WHERE contact_email = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_hull_accumulation_open_2: %d rows', len(frame))
    return frame


def load_hull_accumulation_period_2(conn, accumulation_no: str) -> pd.DataFrame:
    """Read the hull accumulation rows for one accumulation no and tidy the column types."""
    query = (
        "SELECT accumulation_no, hull_ref, insured_name, vessel_name, port_of_discharge, voyage_ref "
        "FROM qnm.hull_accumulation WHERE accumulation_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(accumulation_no,))
    log.info('load_hull_accumulation_period_2: %d rows', len(frame))
    return frame


def load_hull_accumulation_daily(conn, contact_email: str) -> pd.DataFrame:
    """Read the hull accumulation rows for one contact email and tidy the column types."""
    query = (
        "SELECT accumulation_no, hull_ref, insured_name, vessel_name, port_of_discharge, voyage_ref "
        "FROM qnm.hull_accumulation WHERE contact_email = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_hull_accumulation_daily: %d rows', len(frame))
    return frame


def is_hull_accumulation_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull accumulation validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_accumulation_daily_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the hull accumulation rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT accumulation_no, hull_ref, insured_name, vessel_name, port_of_discharge, voyage_ref "
        "FROM qnm.hull_accumulation WHERE voyage_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_hull_accumulation_daily_2: %d rows', len(frame))
    return frame


def is_hull_accumulation_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull accumulation allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_accumulation_open_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the hull accumulation rows for one contact email and tidy the column types."""
    query = (
        "SELECT accumulation_no, hull_ref, insured_name, vessel_name, port_of_discharge, voyage_ref "
        "FROM qnm.hull_accumulation WHERE contact_email = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_hull_accumulation_open_3: %d rows', len(frame))
    return frame


def load_hull_accumulation_daily_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the hull accumulation rows for one insured name and tidy the column types."""
    query = (
        "SELECT accumulation_no, hull_ref, insured_name, vessel_name, port_of_discharge, voyage_ref "
        "FROM qnm.hull_accumulation WHERE insured_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_hull_accumulation_daily_3: %d rows', len(frame))
    return frame


def load_hull_accumulation_period_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the hull accumulation rows for one contact email and tidy the column types."""
    query = (
        "SELECT accumulation_no, hull_ref, insured_name, vessel_name, port_of_discharge, voyage_ref "
        "FROM qnm.hull_accumulation WHERE contact_email = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_hull_accumulation_period_3: %d rows', len(frame))
    return frame



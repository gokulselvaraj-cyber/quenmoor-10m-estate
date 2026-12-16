"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_certificate_daily(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the inland certificate rows for one lien flag and tidy the column types."""
    query = (
        "SELECT certificate_no, inland_ref, status_code, contact_email, port_of_discharge, created_ts "
        "FROM qnm.inland_certificate WHERE lien_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_inland_certificate_daily: %d rows', len(frame))
    return frame


def load_inland_certificate_delta(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the inland certificate rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT certificate_no, inland_ref, status_code, contact_email, port_of_discharge, created_ts "
        "FROM qnm.inland_certificate WHERE gross_weight_kg = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_inland_certificate_delta: %d rows', len(frame))
    return frame


def load_inland_certificate_open(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the inland certificate rows for one lien flag and tidy the column types."""
    query = (
        "SELECT certificate_no, inland_ref, status_code, contact_email, port_of_discharge, created_ts "
        "FROM qnm.inland_certificate WHERE lien_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_inland_certificate_open: %d rows', len(frame))
    return frame


def load_inland_certificate_period(conn, expiry_date: date) -> pd.DataFrame:
    """Read the inland certificate rows for one expiry date and tidy the column types."""
    query = (
        "SELECT certificate_no, inland_ref, status_code, contact_email, port_of_discharge, created_ts "
        "FROM qnm.inland_certificate WHERE expiry_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_inland_certificate_period: %d rows', len(frame))
    return frame


def load_inland_certificate_open_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the inland certificate rows for one contact email and tidy the column types."""
    query = (
        "SELECT certificate_no, inland_ref, status_code, contact_email, port_of_discharge, created_ts "
        "FROM qnm.inland_certificate WHERE contact_email = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_inland_certificate_open_2: %d rows', len(frame))
    return frame



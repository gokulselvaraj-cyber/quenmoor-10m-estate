"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_surveyor_delta(conn, broker_ref: str) -> pd.DataFrame:
    """Read the inland surveyor rows for one broker ref and tidy the column types."""
    query = (
        "SELECT surveyor_no, inland_ref, lien_flag, quantity, insured_name, broker_ref "
        "FROM qnm.inland_surveyor WHERE broker_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_inland_surveyor_delta: %d rows', len(frame))
    return frame


def load_inland_surveyor_open(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the inland surveyor rows for one lien flag and tidy the column types."""
    query = (
        "SELECT surveyor_no, inland_ref, lien_flag, quantity, insured_name, broker_ref "
        "FROM qnm.inland_surveyor WHERE lien_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_inland_surveyor_open: %d rows', len(frame))
    return frame


def load_inland_surveyor_period(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the inland surveyor rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT surveyor_no, inland_ref, lien_flag, quantity, insured_name, broker_ref "
        "FROM qnm.inland_surveyor WHERE cancelled_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_inland_surveyor_period: %d rows', len(frame))
    return frame


def load_inland_surveyor_period_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the inland surveyor rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT surveyor_no, inland_ref, lien_flag, quantity, insured_name, broker_ref "
        "FROM qnm.inland_surveyor WHERE cancelled_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_inland_surveyor_period_2: %d rows', len(frame))
    return frame


def load_inland_surveyor_delta_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the inland surveyor rows for one lien flag and tidy the column types."""
    query = (
        "SELECT surveyor_no, inland_ref, lien_flag, quantity, insured_name, broker_ref "
        "FROM qnm.inland_surveyor WHERE lien_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_inland_surveyor_delta_2: %d rows', len(frame))
    return frame


def load_inland_surveyor_open_2(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the inland surveyor rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT surveyor_no, inland_ref, lien_flag, quantity, insured_name, broker_ref "
        "FROM qnm.inland_surveyor WHERE treaty_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_inland_surveyor_open_2: %d rows', len(frame))
    return frame


def load_inland_surveyor_open_3(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the inland surveyor rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT surveyor_no, inland_ref, lien_flag, quantity, insured_name, broker_ref "
        "FROM qnm.inland_surveyor WHERE cancelled_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_inland_surveyor_open_3: %d rows', len(frame))
    return frame



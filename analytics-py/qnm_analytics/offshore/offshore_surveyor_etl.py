"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_surveyor_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the offshore surveyor rows for one cargo class and tidy the column types."""
    query = (
        "SELECT surveyor_no, offshore_ref, line_count, container_count, port_of_discharge, created_by "
        "FROM qnm.offshore_surveyor WHERE cargo_class = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_offshore_surveyor_delta: %d rows', len(frame))
    return frame


def load_offshore_surveyor_open(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore surveyor rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT surveyor_no, offshore_ref, line_count, container_count, port_of_discharge, created_by "
        "FROM qnm.offshore_surveyor WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    log.info('load_offshore_surveyor_open: %d rows', len(frame))
    return frame


def is_offshore_surveyor_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore surveyor allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_surveyor_period(conn, cargo_class: str) -> pd.DataFrame:
    """Read the offshore surveyor rows for one cargo class and tidy the column types."""
    query = (
        "SELECT surveyor_no, offshore_ref, line_count, container_count, port_of_discharge, created_by "
        "FROM qnm.offshore_surveyor WHERE cargo_class = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_offshore_surveyor_period: %d rows', len(frame))
    return frame


def load_offshore_surveyor_open_2(conn, created_by: str) -> pd.DataFrame:
    """Read the offshore surveyor rows for one created by and tidy the column types."""
    query = (
        "SELECT surveyor_no, offshore_ref, line_count, container_count, port_of_discharge, created_by "
        "FROM qnm.offshore_surveyor WHERE created_by = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_offshore_surveyor_open_2: %d rows', len(frame))
    return frame


def load_offshore_surveyor_period_2(conn, container_count: int) -> pd.DataFrame:
    """Read the offshore surveyor rows for one container count and tidy the column types."""
    query = (
        "SELECT surveyor_no, offshore_ref, line_count, container_count, port_of_discharge, created_by "
        "FROM qnm.offshore_surveyor WHERE container_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_offshore_surveyor_period_2: %d rows', len(frame))
    return frame


def load_offshore_surveyor_period_3(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the offshore surveyor rows for one lien flag and tidy the column types."""
    query = (
        "SELECT surveyor_no, offshore_ref, line_count, container_count, port_of_discharge, created_by "
        "FROM qnm.offshore_surveyor WHERE lien_flag = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_offshore_surveyor_period_3: %d rows', len(frame))
    return frame


def load_offshore_surveyor_daily(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the offshore surveyor rows for one lien flag and tidy the column types."""
    query = (
        "SELECT surveyor_no, offshore_ref, line_count, container_count, port_of_discharge, created_by "
        "FROM qnm.offshore_surveyor WHERE lien_flag = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_offshore_surveyor_daily: %d rows', len(frame))
    return frame


def load_offshore_surveyor_delta_2(conn, surveyor_no: str) -> pd.DataFrame:
    """Read the offshore surveyor rows for one surveyor no and tidy the column types."""
    query = (
        "SELECT surveyor_no, offshore_ref, line_count, container_count, port_of_discharge, created_by "
        "FROM qnm.offshore_surveyor WHERE surveyor_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_no,))
    log.info('load_offshore_surveyor_delta_2: %d rows', len(frame))
    return frame


def load_offshore_surveyor_daily_2(conn, created_by: str) -> pd.DataFrame:
    """Read the offshore surveyor rows for one created by and tidy the column types."""
    query = (
        "SELECT surveyor_no, offshore_ref, line_count, container_count, port_of_discharge, created_by "
        "FROM qnm.offshore_surveyor WHERE created_by = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_offshore_surveyor_daily_2: %d rows', len(frame))
    return frame



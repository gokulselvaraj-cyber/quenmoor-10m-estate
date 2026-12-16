"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_treaty_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project treaty approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_treaty_daily(conn, project_ref: str) -> pd.DataFrame:
    """Read the project treaty rows for one project ref and tidy the column types."""
    query = (
        "SELECT treaty_no, project_ref, remarks, container_count, vessel_name, country_code "
        "FROM qnm.project_treaty WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    log.info('load_project_treaty_daily: %d rows', len(frame))
    return frame


def load_project_treaty_daily_2(conn, country_code: str) -> pd.DataFrame:
    """Read the project treaty rows for one country code and tidy the column types."""
    query = (
        "SELECT treaty_no, project_ref, remarks, container_count, vessel_name, country_code "
        "FROM qnm.project_treaty WHERE country_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_project_treaty_daily_2: %d rows', len(frame))
    return frame


def load_project_treaty_period(conn, project_ref: str) -> pd.DataFrame:
    """Read the project treaty rows for one project ref and tidy the column types."""
    query = (
        "SELECT treaty_no, project_ref, remarks, container_count, vessel_name, country_code "
        "FROM qnm.project_treaty WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    log.info('load_project_treaty_period: %d rows', len(frame))
    return frame


def load_project_treaty_delta(conn, country_code: str) -> pd.DataFrame:
    """Read the project treaty rows for one country code and tidy the column types."""
    query = (
        "SELECT treaty_no, project_ref, remarks, container_count, vessel_name, country_code "
        "FROM qnm.project_treaty WHERE country_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_project_treaty_delta: %d rows', len(frame))
    return frame


def is_project_treaty_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project treaty posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_treaty_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project treaty reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_treaty_period_2(conn, quantity: int) -> pd.DataFrame:
    """Read the project treaty rows for one quantity and tidy the column types."""
    query = (
        "SELECT treaty_no, project_ref, remarks, container_count, vessel_name, country_code "
        "FROM qnm.project_treaty WHERE quantity = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_project_treaty_period_2: %d rows', len(frame))
    return frame


def is_project_treaty_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project treaty enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_treaty_delta_2(conn, treaty_no: str) -> pd.DataFrame:
    """Read the project treaty rows for one treaty no and tidy the column types."""
    query = (
        "SELECT treaty_no, project_ref, remarks, container_count, vessel_name, country_code "
        "FROM qnm.project_treaty WHERE treaty_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_no,))
    log.info('load_project_treaty_delta_2: %d rows', len(frame))
    return frame


def load_project_treaty_open(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the project treaty rows for one lien flag and tidy the column types."""
    query = (
        "SELECT treaty_no, project_ref, remarks, container_count, vessel_name, country_code "
        "FROM qnm.project_treaty WHERE lien_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_project_treaty_open: %d rows', len(frame))
    return frame


def load_project_treaty_period_3(conn, project_ref: str) -> pd.DataFrame:
    """Read the project treaty rows for one project ref and tidy the column types."""
    query = (
        "SELECT treaty_no, project_ref, remarks, container_count, vessel_name, country_code "
        "FROM qnm.project_treaty WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    log.info('load_project_treaty_period_3: %d rows', len(frame))
    return frame


def load_project_treaty_open_2(conn, quantity: int) -> pd.DataFrame:
    """Read the project treaty rows for one quantity and tidy the column types."""
    query = (
        "SELECT treaty_no, project_ref, remarks, container_count, vessel_name, country_code "
        "FROM qnm.project_treaty WHERE quantity = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_project_treaty_open_2: %d rows', len(frame))
    return frame


def load_project_treaty_daily_3(conn, treaty_no: str) -> pd.DataFrame:
    """Read the project treaty rows for one treaty no and tidy the column types."""
    query = (
        "SELECT treaty_no, project_ref, remarks, container_count, vessel_name, country_code "
        "FROM qnm.project_treaty WHERE treaty_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_no,))
    log.info('load_project_treaty_daily_3: %d rows', len(frame))
    return frame



"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_warranty_delta(conn, container_count: int) -> pd.DataFrame:
    """Read the offshore warranty rows for one container count and tidy the column types."""
    query = (
        "SELECT warranty_no, offshore_ref, port_of_loading, lien_flag, remarks, voyage_ref "
        "FROM qnm.offshore_warranty WHERE container_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_offshore_warranty_delta: %d rows', len(frame))
    return frame


def load_offshore_warranty_delta_2(conn, country_code: str) -> pd.DataFrame:
    """Read the offshore warranty rows for one country code and tidy the column types."""
    query = (
        "SELECT warranty_no, offshore_ref, port_of_loading, lien_flag, remarks, voyage_ref "
        "FROM qnm.offshore_warranty WHERE country_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_offshore_warranty_delta_2: %d rows', len(frame))
    return frame


def load_offshore_warranty_period(conn, country_code: str) -> pd.DataFrame:
    """Read the offshore warranty rows for one country code and tidy the column types."""
    query = (
        "SELECT warranty_no, offshore_ref, port_of_loading, lien_flag, remarks, voyage_ref "
        "FROM qnm.offshore_warranty WHERE country_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_offshore_warranty_period: %d rows', len(frame))
    return frame


def load_offshore_warranty_open(conn, contact_email: str) -> pd.DataFrame:
    """Read the offshore warranty rows for one contact email and tidy the column types."""
    query = (
        "SELECT warranty_no, offshore_ref, port_of_loading, lien_flag, remarks, voyage_ref "
        "FROM qnm.offshore_warranty WHERE contact_email = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_offshore_warranty_open: %d rows', len(frame))
    return frame


def load_offshore_warranty_daily(conn, status_code: str) -> pd.DataFrame:
    """Read the offshore warranty rows for one status code and tidy the column types."""
    query = (
        "SELECT warranty_no, offshore_ref, port_of_loading, lien_flag, remarks, voyage_ref "
        "FROM qnm.offshore_warranty WHERE status_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_offshore_warranty_daily: %d rows', len(frame))
    return frame


def is_offshore_warranty_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore warranty reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_warranty_period_2(conn, status_code: str) -> pd.DataFrame:
    """Read the offshore warranty rows for one status code and tidy the column types."""
    query = (
        "SELECT warranty_no, offshore_ref, port_of_loading, lien_flag, remarks, voyage_ref "
        "FROM qnm.offshore_warranty WHERE status_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_offshore_warranty_period_2: %d rows', len(frame))
    return frame


def load_offshore_warranty_daily_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the offshore warranty rows for one contact email and tidy the column types."""
    query = (
        "SELECT warranty_no, offshore_ref, port_of_loading, lien_flag, remarks, voyage_ref "
        "FROM qnm.offshore_warranty WHERE contact_email = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_offshore_warranty_daily_2: %d rows', len(frame))
    return frame


def load_offshore_warranty_delta_3(conn, container_count: int) -> pd.DataFrame:
    """Read the offshore warranty rows for one container count and tidy the column types."""
    query = (
        "SELECT warranty_no, offshore_ref, port_of_loading, lien_flag, remarks, voyage_ref "
        "FROM qnm.offshore_warranty WHERE container_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_offshore_warranty_delta_3: %d rows', len(frame))
    return frame


def load_offshore_warranty_open_2(conn, country_code: str) -> pd.DataFrame:
    """Read the offshore warranty rows for one country code and tidy the column types."""
    query = (
        "SELECT warranty_no, offshore_ref, port_of_loading, lien_flag, remarks, voyage_ref "
        "FROM qnm.offshore_warranty WHERE country_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_offshore_warranty_open_2: %d rows', len(frame))
    return frame


def load_offshore_warranty_daily_3(conn, remarks: str) -> pd.DataFrame:
    """Read the offshore warranty rows for one remarks and tidy the column types."""
    query = (
        "SELECT warranty_no, offshore_ref, port_of_loading, lien_flag, remarks, voyage_ref "
        "FROM qnm.offshore_warranty WHERE remarks = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_offshore_warranty_daily_3: %d rows', len(frame))
    return frame


def is_offshore_warranty_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore warranty loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



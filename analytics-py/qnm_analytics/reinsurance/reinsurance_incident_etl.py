"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_incident_open(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the reinsurance incident rows for one lien flag and tidy the column types."""
    query = (
        "SELECT incident_no, reinsurance_ref, created_ts, lien_flag, status_code, vessel_name "
        "FROM qnm.reinsurance_incident WHERE lien_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_incident_open: %d rows', len(frame))
    return frame


def load_reinsurance_incident_period(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the reinsurance incident rows for one lien flag and tidy the column types."""
    query = (
        "SELECT incident_no, reinsurance_ref, created_ts, lien_flag, status_code, vessel_name "
        "FROM qnm.reinsurance_incident WHERE lien_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_incident_period: %d rows', len(frame))
    return frame


def load_reinsurance_incident_daily(conn, status_code: str) -> pd.DataFrame:
    """Read the reinsurance incident rows for one status code and tidy the column types."""
    query = (
        "SELECT incident_no, reinsurance_ref, created_ts, lien_flag, status_code, vessel_name "
        "FROM qnm.reinsurance_incident WHERE status_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_incident_daily: %d rows', len(frame))
    return frame


def load_reinsurance_incident_period_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the reinsurance incident rows for one vessel name and tidy the column types."""
    query = (
        "SELECT incident_no, reinsurance_ref, created_ts, lien_flag, status_code, vessel_name "
        "FROM qnm.reinsurance_incident WHERE vessel_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_incident_period_2: %d rows', len(frame))
    return frame


def is_reinsurance_incident_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance incident flags ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_incident_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance incident flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_incident_open_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the reinsurance incident rows for one lien flag and tidy the column types."""
    query = (
        "SELECT incident_no, reinsurance_ref, created_ts, lien_flag, status_code, vessel_name "
        "FROM qnm.reinsurance_incident WHERE lien_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_incident_open_2: %d rows', len(frame))
    return frame



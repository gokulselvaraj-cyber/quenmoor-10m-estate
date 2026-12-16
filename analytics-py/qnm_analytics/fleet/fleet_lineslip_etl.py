"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_lineslip_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet lineslip validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_lineslip_delta(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the fleet lineslip rows for one approved flag and tidy the column types."""
    query = (
        "SELECT lineslip_no, fleet_ref, voyage_ref, vessel_name, updated_ts, created_by "
        "FROM qnm.fleet_lineslip WHERE approved_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_lineslip_delta: %d rows', len(frame))
    return frame


def load_fleet_lineslip_delta_2(conn, status_code: str) -> pd.DataFrame:
    """Read the fleet lineslip rows for one status code and tidy the column types."""
    query = (
        "SELECT lineslip_no, fleet_ref, voyage_ref, vessel_name, updated_ts, created_by "
        "FROM qnm.fleet_lineslip WHERE status_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_lineslip_delta_2: %d rows', len(frame))
    return frame


def load_fleet_lineslip_open(conn, lineslip_no: str) -> pd.DataFrame:
    """Read the fleet lineslip rows for one lineslip no and tidy the column types."""
    query = (
        "SELECT lineslip_no, fleet_ref, voyage_ref, vessel_name, updated_ts, created_by "
        "FROM qnm.fleet_lineslip WHERE lineslip_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(lineslip_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_lineslip_open: %d rows', len(frame))
    return frame


def is_fleet_lineslip_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet lineslip reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_lineslip_delta_3(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the fleet lineslip rows for one lien flag and tidy the column types."""
    query = (
        "SELECT lineslip_no, fleet_ref, voyage_ref, vessel_name, updated_ts, created_by "
        "FROM qnm.fleet_lineslip WHERE lien_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_lineslip_delta_3: %d rows', len(frame))
    return frame



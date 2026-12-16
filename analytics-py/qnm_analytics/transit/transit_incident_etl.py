"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_incident_delta(conn, status_code: str) -> pd.DataFrame:
    """Read the transit incident rows for one status code and tidy the column types."""
    query = (
        "SELECT incident_no, transit_ref, vessel_name, status_code, contact_email, broker_ref "
        "FROM qnm.transit_incident WHERE status_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_transit_incident_delta: %d rows', len(frame))
    return frame


def load_transit_incident_daily(conn, status_code: str) -> pd.DataFrame:
    """Read the transit incident rows for one status code and tidy the column types."""
    query = (
        "SELECT incident_no, transit_ref, vessel_name, status_code, contact_email, broker_ref "
        "FROM qnm.transit_incident WHERE status_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_transit_incident_daily: %d rows', len(frame))
    return frame


def load_transit_incident_delta_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the transit incident rows for one rate pct and tidy the column types."""
    query = (
        "SELECT incident_no, transit_ref, vessel_name, status_code, contact_email, broker_ref "
        "FROM qnm.transit_incident WHERE rate_pct = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    log.info('load_transit_incident_delta_2: %d rows', len(frame))
    return frame


def load_transit_incident_delta_3(conn, vessel_name: str) -> pd.DataFrame:
    """Read the transit incident rows for one vessel name and tidy the column types."""
    query = (
        "SELECT incident_no, transit_ref, vessel_name, status_code, contact_email, broker_ref "
        "FROM qnm.transit_incident WHERE vessel_name = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_transit_incident_delta_3: %d rows', len(frame))
    return frame



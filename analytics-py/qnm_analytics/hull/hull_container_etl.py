"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_container_delta(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the hull container rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT container_no, hull_ref, quantity, contact_email, vessel_name, gross_weight_kg "
        "FROM qnm.hull_container WHERE treaty_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_hull_container_delta: %d rows', len(frame))
    return frame


def load_hull_container_open(conn, vessel_name: str) -> pd.DataFrame:
    """Read the hull container rows for one vessel name and tidy the column types."""
    query = (
        "SELECT container_no, hull_ref, quantity, contact_email, vessel_name, gross_weight_kg "
        "FROM qnm.hull_container WHERE vessel_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_hull_container_open: %d rows', len(frame))
    return frame


def load_hull_container_delta_2(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the hull container rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT container_no, hull_ref, quantity, contact_email, vessel_name, gross_weight_kg "
        "FROM qnm.hull_container WHERE treaty_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_hull_container_delta_2: %d rows', len(frame))
    return frame


def load_hull_container_delta_3(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the hull container rows for one port of loading and tidy the column types."""
    query = (
        "SELECT container_no, hull_ref, quantity, contact_email, vessel_name, gross_weight_kg "
        "FROM qnm.hull_container WHERE port_of_loading = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_hull_container_delta_3: %d rows', len(frame))
    return frame



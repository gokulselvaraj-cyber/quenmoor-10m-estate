"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_lineslip_delta(conn, container_count: int) -> pd.DataFrame:
    """Read the broker lineslip rows for one container count and tidy the column types."""
    query = (
        "SELECT lineslip_no, broker_ref, voyage_ref, updated_ts, country_code, container_count "
        "FROM qnm.broker_lineslip WHERE container_count = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_lineslip_delta: %d rows', len(frame))
    return frame


def load_broker_lineslip_open(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the broker lineslip rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT lineslip_no, broker_ref, voyage_ref, updated_ts, country_code, container_count "
        "FROM qnm.broker_lineslip WHERE gross_weight_kg = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_lineslip_open: %d rows', len(frame))
    return frame


def load_broker_lineslip_daily(conn, quantity: int) -> pd.DataFrame:
    """Read the broker lineslip rows for one quantity and tidy the column types."""
    query = (
        "SELECT lineslip_no, broker_ref, voyage_ref, updated_ts, country_code, container_count "
        "FROM qnm.broker_lineslip WHERE quantity = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_lineslip_daily: %d rows', len(frame))
    return frame


def load_broker_lineslip_delta_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the broker lineslip rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT lineslip_no, broker_ref, voyage_ref, updated_ts, country_code, container_count "
        "FROM qnm.broker_lineslip WHERE port_of_discharge = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_lineslip_delta_2: %d rows', len(frame))
    return frame



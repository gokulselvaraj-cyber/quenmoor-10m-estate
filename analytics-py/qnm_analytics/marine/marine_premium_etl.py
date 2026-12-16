"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_premium_open(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the marine premium rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT premium_no, marine_ref, port_of_discharge, gross_amount, lien_flag, surveyor_ref "
        "FROM qnm.marine_premium WHERE port_of_discharge = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_premium_open: %d rows', len(frame))
    return frame


def load_marine_premium_open_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the marine premium rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT premium_no, marine_ref, port_of_discharge, gross_amount, lien_flag, surveyor_ref "
        "FROM qnm.marine_premium WHERE surveyor_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_premium_open_2: %d rows', len(frame))
    return frame


def load_marine_premium_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the marine premium rows for one rate pct and tidy the column types."""
    query = (
        "SELECT premium_no, marine_ref, port_of_discharge, gross_amount, lien_flag, surveyor_ref "
        "FROM qnm.marine_premium WHERE rate_pct = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_premium_period: %d rows', len(frame))
    return frame


def load_marine_premium_open_3(conn, created_by: str) -> pd.DataFrame:
    """Read the marine premium rows for one created by and tidy the column types."""
    query = (
        "SELECT premium_no, marine_ref, port_of_discharge, gross_amount, lien_flag, surveyor_ref "
        "FROM qnm.marine_premium WHERE created_by = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_premium_open_3: %d rows', len(frame))
    return frame



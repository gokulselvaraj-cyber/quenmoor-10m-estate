"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_invoice_delta(conn, priority: int) -> pd.DataFrame:
    """Read the offshore invoice rows for one priority and tidy the column types."""
    query = (
        "SELECT invoice_no, offshore_ref, voyage_ref, surveyor_ref, priority, container_count "
        "FROM qnm.offshore_invoice WHERE priority = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_offshore_invoice_delta: %d rows', len(frame))
    return frame


def load_offshore_invoice_daily(conn, vessel_name: str) -> pd.DataFrame:
    """Read the offshore invoice rows for one vessel name and tidy the column types."""
    query = (
        "SELECT invoice_no, offshore_ref, voyage_ref, surveyor_ref, priority, container_count "
        "FROM qnm.offshore_invoice WHERE vessel_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_offshore_invoice_daily: %d rows', len(frame))
    return frame


def load_offshore_invoice_daily_2(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore invoice rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT invoice_no, offshore_ref, voyage_ref, surveyor_ref, priority, container_count "
        "FROM qnm.offshore_invoice WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    log.info('load_offshore_invoice_daily_2: %d rows', len(frame))
    return frame


def is_offshore_invoice_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore invoice enriches when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_invoice_open(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the offshore invoice rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT invoice_no, offshore_ref, voyage_ref, surveyor_ref, priority, container_count "
        "FROM qnm.offshore_invoice WHERE gross_weight_kg = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    log.info('load_offshore_invoice_open: %d rows', len(frame))
    return frame


def load_offshore_invoice_delta_2(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore invoice rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT invoice_no, offshore_ref, voyage_ref, surveyor_ref, priority, container_count "
        "FROM qnm.offshore_invoice WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    log.info('load_offshore_invoice_delta_2: %d rows', len(frame))
    return frame



"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_manifest_period(conn, manifest_no: str) -> pd.DataFrame:
    """Read the liability manifest rows for one manifest no and tidy the column types."""
    query = (
        "SELECT manifest_no, liability_ref, port_of_loading, priority, country_code, vessel_name "
        "FROM qnm.liability_manifest WHERE manifest_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(manifest_no,))
    log.info('load_liability_manifest_period: %d rows', len(frame))
    return frame


def load_liability_manifest_delta(conn, vessel_name: str) -> pd.DataFrame:
    """Read the liability manifest rows for one vessel name and tidy the column types."""
    query = (
        "SELECT manifest_no, liability_ref, port_of_loading, priority, country_code, vessel_name "
        "FROM qnm.liability_manifest WHERE vessel_name = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_liability_manifest_delta: %d rows', len(frame))
    return frame


def load_liability_manifest_open(conn, cargo_class: str) -> pd.DataFrame:
    """Read the liability manifest rows for one cargo class and tidy the column types."""
    query = (
        "SELECT manifest_no, liability_ref, port_of_loading, priority, country_code, vessel_name "
        "FROM qnm.liability_manifest WHERE cargo_class = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_liability_manifest_open: %d rows', len(frame))
    return frame


def is_liability_manifest_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability manifest reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_manifest_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability manifest reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')



"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_salvage_delta(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the marine salvage rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT salvage_no, marine_ref, status_code, created_by, line_count, voyage_ref "
        "FROM qnm.marine_salvage WHERE treaty_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_marine_salvage_delta: %d rows', len(frame))
    return frame


def load_marine_salvage_period(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the marine salvage rows for one lien flag and tidy the column types."""
    query = (
        "SELECT salvage_no, marine_ref, status_code, created_by, line_count, voyage_ref "
        "FROM qnm.marine_salvage WHERE lien_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_marine_salvage_period: %d rows', len(frame))
    return frame


def is_marine_salvage_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine salvage allocates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_salvage_daily(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine salvage rows for one marine ref and tidy the column types."""
    query = (
        "SELECT salvage_no, marine_ref, status_code, created_by, line_count, voyage_ref "
        "FROM qnm.marine_salvage WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    log.info('load_marine_salvage_daily: %d rows', len(frame))
    return frame



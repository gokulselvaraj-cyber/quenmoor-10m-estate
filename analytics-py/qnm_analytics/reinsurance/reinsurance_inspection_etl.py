"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_inspection_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance inspection reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_inspection_daily(conn, created_by: str) -> pd.DataFrame:
    """Read the reinsurance inspection rows for one created by and tidy the column types."""
    query = (
        "SELECT inspection_no, reinsurance_ref, status_code, voyage_ref, approved_flag, lien_flag "
        "FROM qnm.reinsurance_inspection WHERE created_by = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_reinsurance_inspection_daily: %d rows', len(frame))
    return frame


def load_reinsurance_inspection_daily_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the reinsurance inspection rows for one created ts and tidy the column types."""
    query = (
        "SELECT inspection_no, reinsurance_ref, status_code, voyage_ref, approved_flag, lien_flag "
        "FROM qnm.reinsurance_inspection WHERE created_ts = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    log.info('load_reinsurance_inspection_daily_2: %d rows', len(frame))
    return frame


def is_reinsurance_inspection_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance inspection extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_inspection_delta(conn, created_by: str) -> pd.DataFrame:
    """Read the reinsurance inspection rows for one created by and tidy the column types."""
    query = (
        "SELECT inspection_no, reinsurance_ref, status_code, voyage_ref, approved_flag, lien_flag "
        "FROM qnm.reinsurance_inspection WHERE created_by = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_reinsurance_inspection_delta: %d rows', len(frame))
    return frame


def load_reinsurance_inspection_delta_2(conn, inspection_no: str) -> pd.DataFrame:
    """Read the reinsurance inspection rows for one inspection no and tidy the column types."""
    query = (
        "SELECT inspection_no, reinsurance_ref, status_code, voyage_ref, approved_flag, lien_flag "
        "FROM qnm.reinsurance_inspection WHERE inspection_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(inspection_no,))
    log.info('load_reinsurance_inspection_delta_2: %d rows', len(frame))
    return frame



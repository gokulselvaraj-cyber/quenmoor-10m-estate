"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_endorsement_daily(conn, remarks: str) -> pd.DataFrame:
    """Read the project endorsement rows for one remarks and tidy the column types."""
    query = (
        "SELECT endorsement_no, project_ref, status_code, updated_ts, gross_amount, lien_flag "
        "FROM qnm.project_endorsement WHERE remarks = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_endorsement_daily: %d rows', len(frame))
    return frame


def load_project_endorsement_open(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the project endorsement rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT endorsement_no, project_ref, status_code, updated_ts, gross_amount, lien_flag "
        "FROM qnm.project_endorsement WHERE cancelled_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_endorsement_open: %d rows', len(frame))
    return frame


def load_project_endorsement_period(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the project endorsement rows for one gross amount and tidy the column types."""
    query = (
        "SELECT endorsement_no, project_ref, status_code, updated_ts, gross_amount, lien_flag "
        "FROM qnm.project_endorsement WHERE gross_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_endorsement_period: %d rows', len(frame))
    return frame


def is_project_endorsement_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project endorsement allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_endorsement_period_2(conn, remarks: str) -> pd.DataFrame:
    """Read the project endorsement rows for one remarks and tidy the column types."""
    query = (
        "SELECT endorsement_no, project_ref, status_code, updated_ts, gross_amount, lien_flag "
        "FROM qnm.project_endorsement WHERE remarks = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_endorsement_period_2: %d rows', len(frame))
    return frame



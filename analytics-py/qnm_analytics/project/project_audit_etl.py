"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_audit_period(conn, project_ref: str) -> pd.DataFrame:
    """Read the project audit rows for one project ref and tidy the column types."""
    query = (
        "SELECT audit_no, project_ref, updated_ts, gross_amount, expiry_date, created_ts "
        "FROM qnm.project_audit WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_project_audit_period: %d rows', len(frame))
    return frame


def load_project_audit_delta(conn, contact_email: str) -> pd.DataFrame:
    """Read the project audit rows for one contact email and tidy the column types."""
    query = (
        "SELECT audit_no, project_ref, updated_ts, gross_amount, expiry_date, created_ts "
        "FROM qnm.project_audit WHERE contact_email = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_project_audit_delta: %d rows', len(frame))
    return frame


def load_project_audit_open(conn, expiry_date: date) -> pd.DataFrame:
    """Read the project audit rows for one expiry date and tidy the column types."""
    query = (
        "SELECT audit_no, project_ref, updated_ts, gross_amount, expiry_date, created_ts "
        "FROM qnm.project_audit WHERE expiry_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_project_audit_open: %d rows', len(frame))
    return frame


def load_project_audit_delta_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the project audit rows for one gross amount and tidy the column types."""
    query = (
        "SELECT audit_no, project_ref, updated_ts, gross_amount, expiry_date, created_ts "
        "FROM qnm.project_audit WHERE gross_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_project_audit_delta_2: %d rows', len(frame))
    return frame


def load_project_audit_period_2(conn, audit_no: str) -> pd.DataFrame:
    """Read the project audit rows for one audit no and tidy the column types."""
    query = (
        "SELECT audit_no, project_ref, updated_ts, gross_amount, expiry_date, created_ts "
        "FROM qnm.project_audit WHERE audit_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(audit_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_project_audit_period_2: %d rows', len(frame))
    return frame



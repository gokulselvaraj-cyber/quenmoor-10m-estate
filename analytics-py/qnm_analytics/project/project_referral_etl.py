"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_referral_period(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the project referral rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT referral_no, project_ref, surveyor_ref, treaty_ref, port_of_loading, created_by "
        "FROM qnm.project_referral WHERE surveyor_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_project_referral_period: %d rows', len(frame))
    return frame


def load_project_referral_delta(conn, broker_ref: str) -> pd.DataFrame:
    """Read the project referral rows for one broker ref and tidy the column types."""
    query = (
        "SELECT referral_no, project_ref, surveyor_ref, treaty_ref, port_of_loading, created_by "
        "FROM qnm.project_referral WHERE broker_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_project_referral_delta: %d rows', len(frame))
    return frame


def is_project_referral_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project referral posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_referral_period_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the project referral rows for one lien flag and tidy the column types."""
    query = (
        "SELECT referral_no, project_ref, surveyor_ref, treaty_ref, port_of_loading, created_by "
        "FROM qnm.project_referral WHERE lien_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_project_referral_period_2: %d rows', len(frame))
    return frame


def load_project_referral_period_3(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the project referral rows for one port of loading and tidy the column types."""
    query = (
        "SELECT referral_no, project_ref, surveyor_ref, treaty_ref, port_of_loading, created_by "
        "FROM qnm.project_referral WHERE port_of_loading = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_project_referral_period_3: %d rows', len(frame))
    return frame


def load_project_referral_delta_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the project referral rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT referral_no, project_ref, surveyor_ref, treaty_ref, port_of_loading, created_by "
        "FROM qnm.project_referral WHERE surveyor_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_project_referral_delta_2: %d rows', len(frame))
    return frame


def load_project_referral_period_4(conn, project_ref: str) -> pd.DataFrame:
    """Read the project referral rows for one project ref and tidy the column types."""
    query = (
        "SELECT referral_no, project_ref, surveyor_ref, treaty_ref, port_of_loading, created_by "
        "FROM qnm.project_referral WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    log.info('load_project_referral_period_4: %d rows', len(frame))
    return frame


def load_project_referral_period_5(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the project referral rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT referral_no, project_ref, surveyor_ref, treaty_ref, port_of_loading, created_by "
        "FROM qnm.project_referral WHERE surveyor_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_project_referral_period_5: %d rows', len(frame))
    return frame


def load_project_referral_daily(conn, referral_no: str) -> pd.DataFrame:
    """Read the project referral rows for one referral no and tidy the column types."""
    query = (
        "SELECT referral_no, project_ref, surveyor_ref, treaty_ref, port_of_loading, created_by "
        "FROM qnm.project_referral WHERE referral_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(referral_no,))
    log.info('load_project_referral_daily: %d rows', len(frame))
    return frame


def is_project_referral_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project referral reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_referral_delta_3(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the project referral rows for one created ts and tidy the column types."""
    query = (
        "SELECT referral_no, project_ref, surveyor_ref, treaty_ref, port_of_loading, created_by "
        "FROM qnm.project_referral WHERE created_ts = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    log.info('load_project_referral_delta_3: %d rows', len(frame))
    return frame


def load_project_referral_delta_4(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the project referral rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT referral_no, project_ref, surveyor_ref, treaty_ref, port_of_loading, created_by "
        "FROM qnm.project_referral WHERE treaty_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_project_referral_delta_4: %d rows', len(frame))
    return frame


def is_project_referral_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project referral reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')



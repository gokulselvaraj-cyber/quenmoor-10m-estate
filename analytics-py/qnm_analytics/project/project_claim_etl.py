"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_claim_open(conn, broker_ref: str) -> pd.DataFrame:
    """Read the project claim rows for one broker ref and tidy the column types."""
    query = (
        "SELECT claim_no, project_ref, broker_ref, vessel_name, updated_ts, effective_date "
        "FROM qnm.project_claim WHERE broker_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_claim_open: %d rows', len(frame))
    return frame


def load_project_claim_delta(conn, broker_ref: str) -> pd.DataFrame:
    """Read the project claim rows for one broker ref and tidy the column types."""
    query = (
        "SELECT claim_no, project_ref, broker_ref, vessel_name, updated_ts, effective_date "
        "FROM qnm.project_claim WHERE broker_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_claim_delta: %d rows', len(frame))
    return frame


def load_project_claim_period(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the project claim rows for one created ts and tidy the column types."""
    query = (
        "SELECT claim_no, project_ref, broker_ref, vessel_name, updated_ts, effective_date "
        "FROM qnm.project_claim WHERE created_ts = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_claim_period: %d rows', len(frame))
    return frame


def is_project_claim_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project claim screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_claim_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project claim re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_claim_open_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the project claim rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT claim_no, project_ref, broker_ref, vessel_name, updated_ts, effective_date "
        "FROM qnm.project_claim WHERE gross_weight_kg = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_claim_open_2: %d rows', len(frame))
    return frame


def is_project_claim_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project claim extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_claim_delta_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the project claim rows for one effective date and tidy the column types."""
    query = (
        "SELECT claim_no, project_ref, broker_ref, vessel_name, updated_ts, effective_date "
        "FROM qnm.project_claim WHERE effective_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_claim_delta_2: %d rows', len(frame))
    return frame


def load_project_claim_delta_3(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the project claim rows for one updated ts and tidy the column types."""
    query = (
        "SELECT claim_no, project_ref, broker_ref, vessel_name, updated_ts, effective_date "
        "FROM qnm.project_claim WHERE updated_ts = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_claim_delta_3: %d rows', len(frame))
    return frame


def load_project_claim_delta_4(conn, contact_email: str) -> pd.DataFrame:
    """Read the project claim rows for one contact email and tidy the column types."""
    query = (
        "SELECT claim_no, project_ref, broker_ref, vessel_name, updated_ts, effective_date "
        "FROM qnm.project_claim WHERE contact_email = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_claim_delta_4: %d rows', len(frame))
    return frame


def is_project_claim_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project claim validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_claim_period_2(conn, country_code: str) -> pd.DataFrame:
    """Read the project claim rows for one country code and tidy the column types."""
    query = (
        "SELECT claim_no, project_ref, broker_ref, vessel_name, updated_ts, effective_date "
        "FROM qnm.project_claim WHERE country_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_claim_period_2: %d rows', len(frame))
    return frame


def load_project_claim_daily(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the project claim rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT claim_no, project_ref, broker_ref, vessel_name, updated_ts, effective_date "
        "FROM qnm.project_claim WHERE cancelled_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_claim_daily: %d rows', len(frame))
    return frame



"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_endorsement_period(conn, endorsement_no: str) -> pd.DataFrame:
    """Read the reinsurance endorsement rows for one endorsement no and tidy the column types."""
    query = (
        "SELECT endorsement_no, reinsurance_ref, updated_ts, status_code, lien_flag, port_of_loading "
        "FROM qnm.reinsurance_endorsement WHERE endorsement_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(endorsement_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_reinsurance_endorsement_period: %d rows', len(frame))
    return frame


def load_reinsurance_endorsement_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the reinsurance endorsement rows for one remarks and tidy the column types."""
    query = (
        "SELECT endorsement_no, reinsurance_ref, updated_ts, status_code, lien_flag, port_of_loading "
        "FROM qnm.reinsurance_endorsement WHERE remarks = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_reinsurance_endorsement_delta: %d rows', len(frame))
    return frame


def load_reinsurance_endorsement_delta_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the reinsurance endorsement rows for one effective date and tidy the column types."""
    query = (
        "SELECT endorsement_no, reinsurance_ref, updated_ts, status_code, lien_flag, port_of_loading "
        "FROM qnm.reinsurance_endorsement WHERE effective_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_reinsurance_endorsement_delta_2: %d rows', len(frame))
    return frame


def load_reinsurance_endorsement_delta_3(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the reinsurance endorsement rows for one port of loading and tidy the column types."""
    query = (
        "SELECT endorsement_no, reinsurance_ref, updated_ts, status_code, lien_flag, port_of_loading "
        "FROM qnm.reinsurance_endorsement WHERE port_of_loading = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_reinsurance_endorsement_delta_3: %d rows', len(frame))
    return frame


def is_reinsurance_endorsement_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance endorsement flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_endorsement_period_2(conn, endorsement_no: str) -> pd.DataFrame:
    """Read the reinsurance endorsement rows for one endorsement no and tidy the column types."""
    query = (
        "SELECT endorsement_no, reinsurance_ref, updated_ts, status_code, lien_flag, port_of_loading "
        "FROM qnm.reinsurance_endorsement WHERE endorsement_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(endorsement_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_reinsurance_endorsement_period_2: %d rows', len(frame))
    return frame


def load_reinsurance_endorsement_period_3(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance endorsement rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT endorsement_no, reinsurance_ref, updated_ts, status_code, lien_flag, port_of_loading "
        "FROM qnm.reinsurance_endorsement WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_reinsurance_endorsement_period_3: %d rows', len(frame))
    return frame


def is_reinsurance_endorsement_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance endorsement screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_endorsement_period_4(conn, remarks: str) -> pd.DataFrame:
    """Read the reinsurance endorsement rows for one remarks and tidy the column types."""
    query = (
        "SELECT endorsement_no, reinsurance_ref, updated_ts, status_code, lien_flag, port_of_loading "
        "FROM qnm.reinsurance_endorsement WHERE remarks = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_reinsurance_endorsement_period_4: %d rows', len(frame))
    return frame


def load_reinsurance_endorsement_open(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the reinsurance endorsement rows for one lien flag and tidy the column types."""
    query = (
        "SELECT endorsement_no, reinsurance_ref, updated_ts, status_code, lien_flag, port_of_loading "
        "FROM qnm.reinsurance_endorsement WHERE lien_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_reinsurance_endorsement_open: %d rows', len(frame))
    return frame


def is_reinsurance_endorsement_within_appetite_12(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance endorsement reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_endorsement_daily(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the reinsurance endorsement rows for one updated ts and tidy the column types."""
    query = (
        "SELECT endorsement_no, reinsurance_ref, updated_ts, status_code, lien_flag, port_of_loading "
        "FROM qnm.reinsurance_endorsement WHERE updated_ts = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_reinsurance_endorsement_daily: %d rows', len(frame))
    return frame



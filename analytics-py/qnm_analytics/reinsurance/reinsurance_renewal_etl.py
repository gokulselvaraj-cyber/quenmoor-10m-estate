"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_renewal_delta(conn, expiry_date: date) -> pd.DataFrame:
    """Read the reinsurance renewal rows for one expiry date and tidy the column types."""
    query = (
        "SELECT renewal_no, reinsurance_ref, container_count, expiry_date, approved_flag, voyage_ref "
        "FROM qnm.reinsurance_renewal WHERE expiry_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_renewal_delta: %d rows', len(frame))
    return frame


def load_reinsurance_renewal_daily(conn, renewal_no: str) -> pd.DataFrame:
    """Read the reinsurance renewal rows for one renewal no and tidy the column types."""
    query = (
        "SELECT renewal_no, reinsurance_ref, container_count, expiry_date, approved_flag, voyage_ref "
        "FROM qnm.reinsurance_renewal WHERE renewal_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(renewal_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_renewal_daily: %d rows', len(frame))
    return frame


def load_reinsurance_renewal_period(conn, expiry_date: date) -> pd.DataFrame:
    """Read the reinsurance renewal rows for one expiry date and tidy the column types."""
    query = (
        "SELECT renewal_no, reinsurance_ref, container_count, expiry_date, approved_flag, voyage_ref "
        "FROM qnm.reinsurance_renewal WHERE expiry_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_renewal_period: %d rows', len(frame))
    return frame


def load_reinsurance_renewal_period_2(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance renewal rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT renewal_no, reinsurance_ref, container_count, expiry_date, approved_flag, voyage_ref "
        "FROM qnm.reinsurance_renewal WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_renewal_period_2: %d rows', len(frame))
    return frame


def load_reinsurance_renewal_delta_2(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance renewal rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT renewal_no, reinsurance_ref, container_count, expiry_date, approved_flag, voyage_ref "
        "FROM qnm.reinsurance_renewal WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_renewal_delta_2: %d rows', len(frame))
    return frame


def is_reinsurance_renewal_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance renewal enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_renewal_delta_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the reinsurance renewal rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT renewal_no, reinsurance_ref, container_count, expiry_date, approved_flag, voyage_ref "
        "FROM qnm.reinsurance_renewal WHERE voyage_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_renewal_delta_3: %d rows', len(frame))
    return frame


def is_reinsurance_renewal_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance renewal posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_renewal_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance renewal extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_renewal_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance renewal validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_renewal_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance renewal flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_renewal_delta_4(conn, renewal_no: str) -> pd.DataFrame:
    """Read the reinsurance renewal rows for one renewal no and tidy the column types."""
    query = (
        "SELECT renewal_no, reinsurance_ref, container_count, expiry_date, approved_flag, voyage_ref "
        "FROM qnm.reinsurance_renewal WHERE renewal_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(renewal_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_renewal_delta_4: %d rows', len(frame))
    return frame


def load_reinsurance_renewal_open(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the reinsurance renewal rows for one lien flag and tidy the column types."""
    query = (
        "SELECT renewal_no, reinsurance_ref, container_count, expiry_date, approved_flag, voyage_ref "
        "FROM qnm.reinsurance_renewal WHERE lien_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_renewal_open: %d rows', len(frame))
    return frame



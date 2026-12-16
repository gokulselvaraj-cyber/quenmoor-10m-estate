"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_rate_delta(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the reinsurance rate rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT rate_no, reinsurance_ref, expiry_date, peril_code, cancelled_flag, surveyor_ref "
        "FROM qnm.reinsurance_rate WHERE cancelled_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_rate_delta: %d rows', len(frame))
    return frame


def load_reinsurance_rate_delta_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the reinsurance rate rows for one peril code and tidy the column types."""
    query = (
        "SELECT rate_no, reinsurance_ref, expiry_date, peril_code, cancelled_flag, surveyor_ref "
        "FROM qnm.reinsurance_rate WHERE peril_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_rate_delta_2: %d rows', len(frame))
    return frame


def is_reinsurance_rate_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance rate reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_rate_open(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance rate rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT rate_no, reinsurance_ref, expiry_date, peril_code, cancelled_flag, surveyor_ref "
        "FROM qnm.reinsurance_rate WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_rate_open: %d rows', len(frame))
    return frame


def load_reinsurance_rate_delta_3(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance rate rows for one gross amount and tidy the column types."""
    query = (
        "SELECT rate_no, reinsurance_ref, expiry_date, peril_code, cancelled_flag, surveyor_ref "
        "FROM qnm.reinsurance_rate WHERE gross_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_rate_delta_3: %d rows', len(frame))
    return frame


def is_reinsurance_rate_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance rate flags ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_rate_daily(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the reinsurance rate rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT rate_no, reinsurance_ref, expiry_date, peril_code, cancelled_flag, surveyor_ref "
        "FROM qnm.reinsurance_rate WHERE cancelled_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_rate_daily: %d rows', len(frame))
    return frame


def is_reinsurance_rate_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance rate screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_rate_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance rate enriches when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_rate_period(conn, created_by: str) -> pd.DataFrame:
    """Read the reinsurance rate rows for one created by and tidy the column types."""
    query = (
        "SELECT rate_no, reinsurance_ref, expiry_date, peril_code, cancelled_flag, surveyor_ref "
        "FROM qnm.reinsurance_rate WHERE created_by = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_rate_period: %d rows', len(frame))
    return frame


def is_reinsurance_rate_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance rate validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_rate_delta_4(conn, expiry_date: date) -> pd.DataFrame:
    """Read the reinsurance rate rows for one expiry date and tidy the column types."""
    query = (
        "SELECT rate_no, reinsurance_ref, expiry_date, peril_code, cancelled_flag, surveyor_ref "
        "FROM qnm.reinsurance_rate WHERE expiry_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_rate_delta_4: %d rows', len(frame))
    return frame


def load_reinsurance_rate_delta_5(conn, rate_no: str) -> pd.DataFrame:
    """Read the reinsurance rate rows for one rate no and tidy the column types."""
    query = (
        "SELECT rate_no, reinsurance_ref, expiry_date, peril_code, cancelled_flag, surveyor_ref "
        "FROM qnm.reinsurance_rate WHERE rate_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_rate_delta_5: %d rows', len(frame))
    return frame



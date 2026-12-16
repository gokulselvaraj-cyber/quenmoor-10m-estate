"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_exclusion_open(conn, exclusion_no: str) -> pd.DataFrame:
    """Read the reinsurance exclusion rows for one exclusion no and tidy the column types."""
    query = (
        "SELECT exclusion_no, reinsurance_ref, remarks, lien_flag, treaty_ref, contact_email "
        "FROM qnm.reinsurance_exclusion WHERE exclusion_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(exclusion_no,))
    log.info('load_reinsurance_exclusion_open: %d rows', len(frame))
    return frame


def is_reinsurance_exclusion_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance exclusion approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_exclusion_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance exclusion allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_exclusion_open_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the reinsurance exclusion rows for one insured name and tidy the column types."""
    query = (
        "SELECT exclusion_no, reinsurance_ref, remarks, lien_flag, treaty_ref, contact_email "
        "FROM qnm.reinsurance_exclusion WHERE insured_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_reinsurance_exclusion_open_2: %d rows', len(frame))
    return frame


def load_reinsurance_exclusion_period(conn, exclusion_no: str) -> pd.DataFrame:
    """Read the reinsurance exclusion rows for one exclusion no and tidy the column types."""
    query = (
        "SELECT exclusion_no, reinsurance_ref, remarks, lien_flag, treaty_ref, contact_email "
        "FROM qnm.reinsurance_exclusion WHERE exclusion_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(exclusion_no,))
    log.info('load_reinsurance_exclusion_period: %d rows', len(frame))
    return frame



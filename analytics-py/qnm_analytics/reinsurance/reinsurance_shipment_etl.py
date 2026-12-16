"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_shipment_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance shipment enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_shipment_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance shipment enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_shipment_daily(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the reinsurance shipment rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT shipment_no, reinsurance_ref, created_ts, net_amount, effective_date, priority "
        "FROM qnm.reinsurance_shipment WHERE cancelled_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_reinsurance_shipment_daily: %d rows', len(frame))
    return frame


def is_reinsurance_shipment_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance shipment recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_shipment_daily_2(conn, shipment_no: str) -> pd.DataFrame:
    """Read the reinsurance shipment rows for one shipment no and tidy the column types."""
    query = (
        "SELECT shipment_no, reinsurance_ref, created_ts, net_amount, effective_date, priority "
        "FROM qnm.reinsurance_shipment WHERE shipment_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(shipment_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_reinsurance_shipment_daily_2: %d rows', len(frame))
    return frame



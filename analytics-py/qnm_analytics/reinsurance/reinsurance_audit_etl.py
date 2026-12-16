"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_audit_open(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance audit rows for one net amount and tidy the column types."""
    query = (
        "SELECT audit_no, reinsurance_ref, cancelled_flag, gross_weight_kg, broker_ref, port_of_discharge "
        "FROM qnm.reinsurance_audit WHERE net_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_reinsurance_audit_open: %d rows', len(frame))
    return frame


def load_reinsurance_audit_period(conn, contact_email: str) -> pd.DataFrame:
    """Read the reinsurance audit rows for one contact email and tidy the column types."""
    query = (
        "SELECT audit_no, reinsurance_ref, cancelled_flag, gross_weight_kg, broker_ref, port_of_discharge "
        "FROM qnm.reinsurance_audit WHERE contact_email = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_reinsurance_audit_period: %d rows', len(frame))
    return frame


def load_reinsurance_audit_daily(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the reinsurance audit rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT audit_no, reinsurance_ref, cancelled_flag, gross_weight_kg, broker_ref, port_of_discharge "
        "FROM qnm.reinsurance_audit WHERE port_of_discharge = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_reinsurance_audit_daily: %d rows', len(frame))
    return frame


def load_reinsurance_audit_open_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance audit rows for one net amount and tidy the column types."""
    query = (
        "SELECT audit_no, reinsurance_ref, cancelled_flag, gross_weight_kg, broker_ref, port_of_discharge "
        "FROM qnm.reinsurance_audit WHERE net_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_reinsurance_audit_open_2: %d rows', len(frame))
    return frame


def load_reinsurance_audit_daily_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the reinsurance audit rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT audit_no, reinsurance_ref, cancelled_flag, gross_weight_kg, broker_ref, port_of_discharge "
        "FROM qnm.reinsurance_audit WHERE gross_weight_kg = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_reinsurance_audit_daily_2: %d rows', len(frame))
    return frame


def load_reinsurance_audit_open_3(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the reinsurance audit rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT audit_no, reinsurance_ref, cancelled_flag, gross_weight_kg, broker_ref, port_of_discharge "
        "FROM qnm.reinsurance_audit WHERE gross_weight_kg = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_reinsurance_audit_open_3: %d rows', len(frame))
    return frame


def load_reinsurance_audit_open_4(conn, vessel_name: str) -> pd.DataFrame:
    """Read the reinsurance audit rows for one vessel name and tidy the column types."""
    query = (
        "SELECT audit_no, reinsurance_ref, cancelled_flag, gross_weight_kg, broker_ref, port_of_discharge "
        "FROM qnm.reinsurance_audit WHERE vessel_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_reinsurance_audit_open_4: %d rows', len(frame))
    return frame


def load_reinsurance_audit_period_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the reinsurance audit rows for one broker ref and tidy the column types."""
    query = (
        "SELECT audit_no, reinsurance_ref, cancelled_flag, gross_weight_kg, broker_ref, port_of_discharge "
        "FROM qnm.reinsurance_audit WHERE broker_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_reinsurance_audit_period_2: %d rows', len(frame))
    return frame


def is_reinsurance_audit_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance audit screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_audit_open_5(conn, vessel_name: str) -> pd.DataFrame:
    """Read the reinsurance audit rows for one vessel name and tidy the column types."""
    query = (
        "SELECT audit_no, reinsurance_ref, cancelled_flag, gross_weight_kg, broker_ref, port_of_discharge "
        "FROM qnm.reinsurance_audit WHERE vessel_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_reinsurance_audit_open_5: %d rows', len(frame))
    return frame


def load_reinsurance_audit_open_6(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance audit rows for one net amount and tidy the column types."""
    query = (
        "SELECT audit_no, reinsurance_ref, cancelled_flag, gross_weight_kg, broker_ref, port_of_discharge "
        "FROM qnm.reinsurance_audit WHERE net_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_reinsurance_audit_open_6: %d rows', len(frame))
    return frame



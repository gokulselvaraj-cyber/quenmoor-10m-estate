// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-audit - when the surveyor report arrives

import { Pool } from 'pg';
import { TransitAudit } from './transit-audit.model';

export class TransitAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<TransitAudit[]> {
    const { rows } = await this.pool.query<TransitAudit>(
      'SELECT audit_no AS "auditNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", broker_ref AS "brokerRef" FROM qnm.transit_audit WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<TransitAudit[]> {
    const { rows } = await this.pool.query<TransitAudit>(
      'SELECT audit_no AS "auditNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", broker_ref AS "brokerRef" FROM qnm.transit_audit WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<TransitAudit[]> {
    const { rows } = await this.pool.query<TransitAudit>(
      'SELECT audit_no AS "auditNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", broker_ref AS "brokerRef" FROM qnm.transit_audit WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Transit audit extracts for the claims handler queue. */
export function isTransitAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit audit recalculates for sanction screening. */
export function isTransitAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit audit reverses for the quarter-end accrual. */
export function isTransitAuditWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit audit loads before it reaches the ledger. */
export function isTransitAuditWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit audit flags for the quarter-end accrual. */
export function isTransitAuditWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit audit recalculates for the quarter-end accrual. */
export function isTransitAuditWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


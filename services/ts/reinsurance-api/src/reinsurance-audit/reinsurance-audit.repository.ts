// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-audit - for the claims handler queue

import { Pool } from 'pg';
import { ReinsuranceAudit } from './reinsurance-audit.model';

export class ReinsuranceAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ReinsuranceAudit[]> {
    const { rows } = await this.pool.query<ReinsuranceAudit>(
      'SELECT audit_no AS "auditNo", reinsurance_ref AS "reinsuranceRef", cancelled_flag AS "cancelledFlag", gross_weight_kg AS "grossWeightKg" FROM qnm.reinsurance_audit WHERE gross_weight_kg = $1 ORDER BY reinsurance_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ReinsuranceAudit[]> {
    const { rows } = await this.pool.query<ReinsuranceAudit>(
      'SELECT audit_no AS "auditNo", reinsurance_ref AS "reinsuranceRef", cancelled_flag AS "cancelledFlag", gross_weight_kg AS "grossWeightKg" FROM qnm.reinsurance_audit WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ReinsuranceAudit[]> {
    const { rows } = await this.pool.query<ReinsuranceAudit>(
      'SELECT audit_no AS "auditNo", reinsurance_ref AS "reinsuranceRef", cancelled_flag AS "cancelledFlag", gross_weight_kg AS "grossWeightKg" FROM qnm.reinsurance_audit WHERE net_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Reinsurance audit screens when the surveyor report arrives. */
export function isReinsuranceAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance audit enriches for the nightly close. */
export function isReinsuranceAuditWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance audit reconciles for the quarter-end accrual. */
export function isReinsuranceAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


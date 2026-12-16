// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-audit - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaReinsuranceAudit } from './emea-reinsurance-audit.model';

export class EmeaReinsuranceAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<EmeaReinsuranceAudit[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceAudit>(
      'SELECT audit_no AS "auditNo", reinsurance_ref AS "reinsuranceRef", rate_pct AS "ratePct", gross_amount AS "grossAmount" FROM qnm.emea_reinsurance_audit WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByAuditNo(auditNo: string): Promise<EmeaReinsuranceAudit[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceAudit>(
      'SELECT audit_no AS "auditNo", reinsurance_ref AS "reinsuranceRef", rate_pct AS "ratePct", gross_amount AS "grossAmount" FROM qnm.emea_reinsurance_audit WHERE audit_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [auditNo],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaReinsuranceAudit[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceAudit>(
      'SELECT audit_no AS "auditNo", reinsurance_ref AS "reinsuranceRef", rate_pct AS "ratePct", gross_amount AS "grossAmount" FROM qnm.emea_reinsurance_audit WHERE settlement_date = $1 ORDER BY reinsurance_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Emea reinsurance audit reconciles for the monthly bordereau. */
export function isEmeaReinsuranceAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


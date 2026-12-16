// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-audit - for the nightly close

import { Pool } from 'pg';
import { EmeaOffshoreAudit } from './emea-offshore-audit.model';

export class EmeaOffshoreAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaOffshoreAudit[]> {
    const { rows } = await this.pool.query<EmeaOffshoreAudit>(
      'SELECT audit_no AS "auditNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", rate_pct AS "ratePct" FROM qnm.emea_offshore_audit WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaOffshoreAudit[]> {
    const { rows } = await this.pool.query<EmeaOffshoreAudit>(
      'SELECT audit_no AS "auditNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", rate_pct AS "ratePct" FROM qnm.emea_offshore_audit WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaOffshoreAudit[]> {
    const { rows } = await this.pool.query<EmeaOffshoreAudit>(
      'SELECT audit_no AS "auditNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", rate_pct AS "ratePct" FROM qnm.emea_offshore_audit WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Emea offshore audit validates after the broker amends the slip. */
export function isEmeaOffshoreAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore audit validates for the claims handler queue. */
export function isEmeaOffshoreAuditWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore audit archives ahead of the audit cut-off. */
export function isEmeaOffshoreAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore audit approves after the broker amends the slip. */
export function isEmeaOffshoreAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore audit allocates for sanction screening. */
export function isEmeaOffshoreAuditWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore audit approves for the nightly close. */
export function isEmeaOffshoreAuditWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore audit approves when the vessel changes flag. */
export function isEmeaOffshoreAuditWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore audit reconciles before it reaches the ledger. */
export function isEmeaOffshoreAuditWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore audit reports on for the quarter-end accrual. */
export function isEmeaOffshoreAuditWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore audit screens for the monthly bordereau. */
export function isEmeaOffshoreAuditWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore audit reverses for the nightly close. */
export function isEmeaOffshoreAuditWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore audit screens once the treaty year rolls over. */
export function isEmeaOffshoreAuditWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


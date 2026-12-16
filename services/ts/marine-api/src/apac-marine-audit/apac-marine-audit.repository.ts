// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-audit - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacMarineAudit } from './apac-marine-audit.model';

export class ApacMarineAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByMarineRef(marineRef: string): Promise<ApacMarineAudit[]> {
    const { rows } = await this.pool.query<ApacMarineAudit>(
      'SELECT audit_no AS "auditNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", contact_email AS "contactEmail" FROM qnm.apac_marine_audit WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100',
      [marineRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacMarineAudit[]> {
    const { rows } = await this.pool.query<ApacMarineAudit>(
      'SELECT audit_no AS "auditNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", contact_email AS "contactEmail" FROM qnm.apac_marine_audit WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacMarineAudit[]> {
    const { rows } = await this.pool.query<ApacMarineAudit>(
      'SELECT audit_no AS "auditNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", contact_email AS "contactEmail" FROM qnm.apac_marine_audit WHERE tax_amount = $1 ORDER BY marine_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Apac marine audit reconciles so finance can reconcile. */
export function isApacMarineAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine audit extracts ahead of the audit cut-off. */
export function isApacMarineAuditWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine audit loads for the nightly close. */
export function isApacMarineAuditWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine audit approves so finance can reconcile. */
export function isApacMarineAuditWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine audit enriches for the monthly bordereau. */
export function isApacMarineAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine audit loads for the claims handler queue. */
export function isApacMarineAuditWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine audit re-rates before it reaches the ledger. */
export function isApacMarineAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine audit reconciles ahead of the audit cut-off. */
export function isApacMarineAuditWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine audit archives for the quarter-end accrual. */
export function isApacMarineAuditWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


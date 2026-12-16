// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-audit - for the monthly bordereau

import { Pool } from 'pg';
import { InlandAudit } from './inland-audit.model';

export class InlandAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<InlandAudit[]> {
    const { rows } = await this.pool.query<InlandAudit>(
      'SELECT audit_no AS "auditNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", country_code AS "countryCode" FROM qnm.inland_audit WHERE effective_date = $1 ORDER BY inland_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<InlandAudit[]> {
    const { rows } = await this.pool.query<InlandAudit>(
      'SELECT audit_no AS "auditNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", country_code AS "countryCode" FROM qnm.inland_audit WHERE insured_name = $1 ORDER BY inland_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByAuditNo(auditNo: string): Promise<InlandAudit[]> {
    const { rows } = await this.pool.query<InlandAudit>(
      'SELECT audit_no AS "auditNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", country_code AS "countryCode" FROM qnm.inland_audit WHERE audit_no = $1 ORDER BY inland_ref LIMIT 500',
      [auditNo],
    );
    return rows;
  }

}

/** Inland audit validates ahead of the audit cut-off. */
export function isInlandAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland audit approves so finance can reconcile. */
export function isInlandAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland audit recalculates for the claims handler queue. */
export function isInlandAuditWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland audit reports on for the quarter-end accrual. */
export function isInlandAuditWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland audit flags after the broker amends the slip. */
export function isInlandAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland audit validates for the claims handler queue. */
export function isInlandAuditWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland audit archives ahead of the audit cut-off. */
export function isInlandAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland audit allocates after the broker amends the slip. */
export function isInlandAuditWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland audit loads ahead of the audit cut-off. */
export function isInlandAuditWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


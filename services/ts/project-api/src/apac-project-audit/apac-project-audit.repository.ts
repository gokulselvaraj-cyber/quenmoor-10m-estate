// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-audit - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacProjectAudit } from './apac-project-audit.model';

export class ApacProjectAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacProjectAudit[]> {
    const { rows } = await this.pool.query<ApacProjectAudit>(
      'SELECT audit_no AS "auditNo", project_ref AS "projectRef", vessel_name AS "vesselName", created_by AS "createdBy" FROM qnm.apac_project_audit WHERE cancelled_flag = $1 ORDER BY project_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacProjectAudit[]> {
    const { rows } = await this.pool.query<ApacProjectAudit>(
      'SELECT audit_no AS "auditNo", project_ref AS "projectRef", vessel_name AS "vesselName", created_by AS "createdBy" FROM qnm.apac_project_audit WHERE tax_amount = $1 ORDER BY project_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<ApacProjectAudit[]> {
    const { rows } = await this.pool.query<ApacProjectAudit>(
      'SELECT audit_no AS "auditNo", project_ref AS "projectRef", vessel_name AS "vesselName", created_by AS "createdBy" FROM qnm.apac_project_audit WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

}

/** Apac project audit screens for the quarter-end accrual. */
export function isApacProjectAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project audit re-rates before it reaches the ledger. */
export function isApacProjectAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project audit validates before it reaches the ledger. */
export function isApacProjectAuditWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project audit allocates so finance can reconcile. */
export function isApacProjectAuditWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project audit allocates when the surveyor report arrives. */
export function isApacProjectAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project audit flags after the broker amends the slip. */
export function isApacProjectAuditWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project audit approves when the surveyor report arrives. */
export function isApacProjectAuditWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project audit posts for the quarter-end accrual. */
export function isApacProjectAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project audit reconciles for sanction screening. */
export function isApacProjectAuditWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project audit allocates when the vessel changes flag. */
export function isApacProjectAuditWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project audit enriches for the quarter-end accrual. */
export function isApacProjectAuditWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


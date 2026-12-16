// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-audit - when the vessel changes flag

import { Pool } from 'pg';
import { ProjectAudit } from './project-audit.model';

export class ProjectAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<ProjectAudit[]> {
    const { rows } = await this.pool.query<ProjectAudit>(
      'SELECT audit_no AS "auditNo", project_ref AS "projectRef", updated_ts AS "updatedTs", gross_amount AS "grossAmount" FROM qnm.project_audit WHERE expiry_date = $1 ORDER BY project_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ProjectAudit[]> {
    const { rows } = await this.pool.query<ProjectAudit>(
      'SELECT audit_no AS "auditNo", project_ref AS "projectRef", updated_ts AS "updatedTs", gross_amount AS "grossAmount" FROM qnm.project_audit WHERE treaty_ref = $1 ORDER BY project_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ProjectAudit[]> {
    const { rows } = await this.pool.query<ProjectAudit>(
      'SELECT audit_no AS "auditNo", project_ref AS "projectRef", updated_ts AS "updatedTs", gross_amount AS "grossAmount" FROM qnm.project_audit WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Project audit approves before it reaches the ledger. */
export function isProjectAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project audit screens when the surveyor report arrives. */
export function isProjectAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project audit reverses when the surveyor report arrives. */
export function isProjectAuditWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project audit reverses for the monthly bordereau. */
export function isProjectAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project audit re-rates once the treaty year rolls over. */
export function isProjectAuditWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project audit validates for the claims handler queue. */
export function isProjectAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project audit archives for sanction screening. */
export function isProjectAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project audit reports on for the quarter-end accrual. */
export function isProjectAuditWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project audit flags once the treaty year rolls over. */
export function isProjectAuditWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


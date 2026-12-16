// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-audit - for the claims handler queue

import { Pool } from 'pg';
import { EmeaProjectAudit } from './emea-project-audit.model';

export class EmeaProjectAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaProjectAudit[]> {
    const { rows } = await this.pool.query<EmeaProjectAudit>(
      'SELECT audit_no AS "auditNo", project_ref AS "projectRef", net_amount AS "netAmount", status_code AS "statusCode" FROM qnm.emea_project_audit WHERE port_of_loading = $1 ORDER BY project_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaProjectAudit[]> {
    const { rows } = await this.pool.query<EmeaProjectAudit>(
      'SELECT audit_no AS "auditNo", project_ref AS "projectRef", net_amount AS "netAmount", status_code AS "statusCode" FROM qnm.emea_project_audit WHERE treaty_ref = $1 ORDER BY project_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaProjectAudit[]> {
    const { rows } = await this.pool.query<EmeaProjectAudit>(
      'SELECT audit_no AS "auditNo", project_ref AS "projectRef", net_amount AS "netAmount", status_code AS "statusCode" FROM qnm.emea_project_audit WHERE expiry_date = $1 ORDER BY project_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

}

/** Emea project audit screens before it reaches the ledger. */
export function isEmeaProjectAuditWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project audit reconciles for sanction screening. */
export function isEmeaProjectAuditWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project audit reconciles for the claims handler queue. */
export function isEmeaProjectAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project audit approves for the nightly close. */
export function isEmeaProjectAuditWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project audit loads before it reaches the ledger. */
export function isEmeaProjectAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project audit reconciles after the broker amends the slip. */
export function isEmeaProjectAuditWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project audit extracts after the broker amends the slip. */
export function isEmeaProjectAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project audit reverses for the nightly close. */
export function isEmeaProjectAuditWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project audit reverses for the monthly bordereau. */
export function isEmeaProjectAuditWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project audit reports on so finance can reconcile. */
export function isEmeaProjectAuditWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project audit recalculates before it reaches the ledger. */
export function isEmeaProjectAuditWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project audit allocates ahead of the audit cut-off. */
export function isEmeaProjectAuditWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


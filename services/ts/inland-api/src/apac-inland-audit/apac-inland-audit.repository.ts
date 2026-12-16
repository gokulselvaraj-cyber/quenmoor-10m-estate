// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-audit - for the claims handler queue

import { Pool } from 'pg';
import { ApacInlandAudit } from './apac-inland-audit.model';

export class ApacInlandAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<ApacInlandAudit[]> {
    const { rows } = await this.pool.query<ApacInlandAudit>(
      'SELECT audit_no AS "auditNo", inland_ref AS "inlandRef", quantity AS "quantity", peril_code AS "perilCode" FROM qnm.apac_inland_audit WHERE vessel_name = $1 ORDER BY inland_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByAuditNo(auditNo: string): Promise<ApacInlandAudit[]> {
    const { rows } = await this.pool.query<ApacInlandAudit>(
      'SELECT audit_no AS "auditNo", inland_ref AS "inlandRef", quantity AS "quantity", peril_code AS "perilCode" FROM qnm.apac_inland_audit WHERE audit_no = $1 ORDER BY inland_ref LIMIT 500',
      [auditNo],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacInlandAudit[]> {
    const { rows } = await this.pool.query<ApacInlandAudit>(
      'SELECT audit_no AS "auditNo", inland_ref AS "inlandRef", quantity AS "quantity", peril_code AS "perilCode" FROM qnm.apac_inland_audit WHERE net_amount = $1 ORDER BY inland_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Apac inland audit extracts ahead of the audit cut-off. */
export function isApacInlandAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland audit archives when the vessel changes flag. */
export function isApacInlandAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland audit posts for the claims handler queue. */
export function isApacInlandAuditWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland audit re-rates before it reaches the ledger. */
export function isApacInlandAuditWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland audit re-rates before it reaches the ledger. */
export function isApacInlandAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland audit reverses so finance can reconcile. */
export function isApacInlandAuditWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland audit validates when the vessel changes flag. */
export function isApacInlandAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland audit re-rates for the nightly close. */
export function isApacInlandAuditWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland audit reconciles after the broker amends the slip. */
export function isApacInlandAuditWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland audit recalculates for the quarter-end accrual. */
export function isApacInlandAuditWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland audit approves before it reaches the ledger. */
export function isApacInlandAuditWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland audit allocates once the treaty year rolls over. */
export function isApacInlandAuditWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland audit posts before it reaches the ledger. */
export function isApacInlandAuditWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


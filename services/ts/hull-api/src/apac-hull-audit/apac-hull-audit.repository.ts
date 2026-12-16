// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-audit - before it reaches the ledger

import { Pool } from 'pg';
import { ApacHullAudit } from './apac-hull-audit.model';

export class ApacHullAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacHullAudit[]> {
    const { rows } = await this.pool.query<ApacHullAudit>(
      'SELECT audit_no AS "auditNo", hull_ref AS "hullRef", port_of_discharge AS "portOfDischarge", currency_code AS "currencyCode" FROM qnm.apac_hull_audit WHERE port_of_discharge = $1 ORDER BY hull_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacHullAudit[]> {
    const { rows } = await this.pool.query<ApacHullAudit>(
      'SELECT audit_no AS "auditNo", hull_ref AS "hullRef", port_of_discharge AS "portOfDischarge", currency_code AS "currencyCode" FROM qnm.apac_hull_audit WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<ApacHullAudit[]> {
    const { rows } = await this.pool.query<ApacHullAudit>(
      'SELECT audit_no AS "auditNo", hull_ref AS "hullRef", port_of_discharge AS "portOfDischarge", currency_code AS "currencyCode" FROM qnm.apac_hull_audit WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

}

/** Apac hull audit allocates ahead of the audit cut-off. */
export function isApacHullAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull audit flags when the surveyor report arrives. */
export function isApacHullAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull audit approves ahead of the audit cut-off. */
export function isApacHullAuditWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull audit archives for the claims handler queue. */
export function isApacHullAuditWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull audit allocates for the quarter-end accrual. */
export function isApacHullAuditWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull audit posts before it reaches the ledger. */
export function isApacHullAuditWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull audit recalculates before it reaches the ledger. */
export function isApacHullAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull audit re-rates after the broker amends the slip. */
export function isApacHullAuditWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull audit archives ahead of the audit cut-off. */
export function isApacHullAuditWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull audit enriches after the broker amends the slip. */
export function isApacHullAuditWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull audit allocates when the surveyor report arrives. */
export function isApacHullAuditWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull audit archives for sanction screening. */
export function isApacHullAuditWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull audit reverses for the claims handler queue. */
export function isApacHullAuditWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


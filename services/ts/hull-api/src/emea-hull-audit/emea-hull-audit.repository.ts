// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-audit - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaHullAudit } from './emea-hull-audit.model';

export class EmeaHullAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByHullRef(hullRef: string): Promise<EmeaHullAudit[]> {
    const { rows } = await this.pool.query<EmeaHullAudit>(
      'SELECT audit_no AS "auditNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", approved_flag AS "approvedFlag" FROM qnm.emea_hull_audit WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaHullAudit[]> {
    const { rows } = await this.pool.query<EmeaHullAudit>(
      'SELECT audit_no AS "auditNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", approved_flag AS "approvedFlag" FROM qnm.emea_hull_audit WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByApprovedFlag2(approvedFlag: boolean): Promise<EmeaHullAudit[]> {
    const { rows } = await this.pool.query<EmeaHullAudit>(
      'SELECT audit_no AS "auditNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", approved_flag AS "approvedFlag" FROM qnm.emea_hull_audit WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea hull audit allocates when the surveyor report arrives. */
export function isEmeaHullAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull audit screens so finance can reconcile. */
export function isEmeaHullAuditWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull audit reverses for the quarter-end accrual. */
export function isEmeaHullAuditWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull audit allocates before it reaches the ledger. */
export function isEmeaHullAuditWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


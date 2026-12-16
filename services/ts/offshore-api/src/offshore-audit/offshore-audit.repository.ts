// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-audit - for the quarter-end accrual

import { Pool } from 'pg';
import { OffshoreAudit } from './offshore-audit.model';

export class OffshoreAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<OffshoreAudit[]> {
    const { rows } = await this.pool.query<OffshoreAudit>(
      'SELECT audit_no AS "auditNo", offshore_ref AS "offshoreRef", port_of_loading AS "portOfLoading", voyage_ref AS "voyageRef" FROM qnm.offshore_audit WHERE priority = $1 ORDER BY offshore_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<OffshoreAudit[]> {
    const { rows } = await this.pool.query<OffshoreAudit>(
      'SELECT audit_no AS "auditNo", offshore_ref AS "offshoreRef", port_of_loading AS "portOfLoading", voyage_ref AS "voyageRef" FROM qnm.offshore_audit WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<OffshoreAudit[]> {
    const { rows } = await this.pool.query<OffshoreAudit>(
      'SELECT audit_no AS "auditNo", offshore_ref AS "offshoreRef", port_of_loading AS "portOfLoading", voyage_ref AS "voyageRef" FROM qnm.offshore_audit WHERE peril_code = $1 ORDER BY offshore_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Offshore audit approves so finance can reconcile. */
export function isOffshoreAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore audit allocates ahead of the audit cut-off. */
export function isOffshoreAuditWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore audit enriches for the claims handler queue. */
export function isOffshoreAuditWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


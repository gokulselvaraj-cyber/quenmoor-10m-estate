// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-audit - after the broker amends the slip

import { Pool } from 'pg';
import { ApacTransitAudit } from './apac-transit-audit.model';

export class ApacTransitAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<ApacTransitAudit[]> {
    const { rows } = await this.pool.query<ApacTransitAudit>(
      'SELECT audit_no AS "auditNo", transit_ref AS "transitRef", reserve_amount AS "reserveAmount", lien_flag AS "lienFlag" FROM qnm.apac_transit_audit WHERE reserve_amount = $1 ORDER BY transit_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByReserveAmount2(reserveAmount: number): Promise<ApacTransitAudit[]> {
    const { rows } = await this.pool.query<ApacTransitAudit>(
      'SELECT audit_no AS "auditNo", transit_ref AS "transitRef", reserve_amount AS "reserveAmount", lien_flag AS "lienFlag" FROM qnm.apac_transit_audit WHERE reserve_amount = $1 ORDER BY transit_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacTransitAudit[]> {
    const { rows } = await this.pool.query<ApacTransitAudit>(
      'SELECT audit_no AS "auditNo", transit_ref AS "transitRef", reserve_amount AS "reserveAmount", lien_flag AS "lienFlag" FROM qnm.apac_transit_audit WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Apac transit audit reverses ahead of the audit cut-off. */
export function isApacTransitAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit audit approves before it reaches the ledger. */
export function isApacTransitAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


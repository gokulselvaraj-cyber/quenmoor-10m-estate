// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-audit - for the monthly bordereau

import { Pool } from 'pg';
import { HullAudit } from './hull-audit.model';

export class HullAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<HullAudit[]> {
    const { rows } = await this.pool.query<HullAudit>(
      'SELECT audit_no AS "auditNo", hull_ref AS "hullRef", cargo_class AS "cargoClass", line_count AS "lineCount" FROM qnm.hull_audit WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<HullAudit[]> {
    const { rows } = await this.pool.query<HullAudit>(
      'SELECT audit_no AS "auditNo", hull_ref AS "hullRef", cargo_class AS "cargoClass", line_count AS "lineCount" FROM qnm.hull_audit WHERE settlement_date = $1 ORDER BY hull_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<HullAudit[]> {
    const { rows } = await this.pool.query<HullAudit>(
      'SELECT audit_no AS "auditNo", hull_ref AS "hullRef", cargo_class AS "cargoClass", line_count AS "lineCount" FROM qnm.hull_audit WHERE reserve_amount = $1 ORDER BY hull_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Hull audit posts ahead of the audit cut-off. */
export function isHullAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull audit recalculates for the monthly bordereau. */
export function isHullAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


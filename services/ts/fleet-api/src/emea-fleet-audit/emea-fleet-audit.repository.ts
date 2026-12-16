// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-audit - for sanction screening

import { Pool } from 'pg';
import { EmeaFleetAudit } from './emea-fleet-audit.model';

export class EmeaFleetAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<EmeaFleetAudit[]> {
    const { rows } = await this.pool.query<EmeaFleetAudit>(
      'SELECT audit_no AS "auditNo", fleet_ref AS "fleetRef", currency_code AS "currencyCode", quantity AS "quantity" FROM qnm.emea_fleet_audit WHERE remarks = $1 ORDER BY fleet_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaFleetAudit[]> {
    const { rows } = await this.pool.query<EmeaFleetAudit>(
      'SELECT audit_no AS "auditNo", fleet_ref AS "fleetRef", currency_code AS "currencyCode", quantity AS "quantity" FROM qnm.emea_fleet_audit WHERE currency_code = $1 ORDER BY fleet_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByCurrencyCode2(currencyCode: string): Promise<EmeaFleetAudit[]> {
    const { rows } = await this.pool.query<EmeaFleetAudit>(
      'SELECT audit_no AS "auditNo", fleet_ref AS "fleetRef", currency_code AS "currencyCode", quantity AS "quantity" FROM qnm.emea_fleet_audit WHERE currency_code = $1 ORDER BY fleet_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Emea fleet audit reverses for the monthly bordereau. */
export function isEmeaFleetAuditWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


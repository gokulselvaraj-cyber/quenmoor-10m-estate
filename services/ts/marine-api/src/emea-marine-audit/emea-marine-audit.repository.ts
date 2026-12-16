// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-audit - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaMarineAudit } from './emea-marine-audit.model';

export class EmeaMarineAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<EmeaMarineAudit[]> {
    const { rows } = await this.pool.query<EmeaMarineAudit>(
      'SELECT audit_no AS "auditNo", marine_ref AS "marineRef", insured_name AS "insuredName", quantity AS "quantity" FROM qnm.emea_marine_audit WHERE cargo_class = $1 ORDER BY marine_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaMarineAudit[]> {
    const { rows } = await this.pool.query<EmeaMarineAudit>(
      'SELECT audit_no AS "auditNo", marine_ref AS "marineRef", insured_name AS "insuredName", quantity AS "quantity" FROM qnm.emea_marine_audit WHERE contact_email = $1 ORDER BY marine_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaMarineAudit[]> {
    const { rows } = await this.pool.query<EmeaMarineAudit>(
      'SELECT audit_no AS "auditNo", marine_ref AS "marineRef", insured_name AS "insuredName", quantity AS "quantity" FROM qnm.emea_marine_audit WHERE gross_weight_kg = $1 ORDER BY marine_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Emea marine audit extracts for the claims handler queue. */
export function isEmeaMarineAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine audit re-rates when the vessel changes flag. */
export function isEmeaMarineAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine audit reconciles for sanction screening. */
export function isEmeaMarineAuditWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


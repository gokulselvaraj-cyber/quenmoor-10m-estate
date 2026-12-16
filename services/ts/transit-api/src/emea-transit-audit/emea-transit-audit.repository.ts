// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-audit - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaTransitAudit } from './emea-transit-audit.model';

export class EmeaTransitAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByAuditNo(auditNo: string): Promise<EmeaTransitAudit[]> {
    const { rows } = await this.pool.query<EmeaTransitAudit>(
      'SELECT audit_no AS "auditNo", transit_ref AS "transitRef", net_amount AS "netAmount", quantity AS "quantity" FROM qnm.emea_transit_audit WHERE audit_no = $1 ORDER BY transit_ref LIMIT 100',
      [auditNo],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaTransitAudit[]> {
    const { rows } = await this.pool.query<EmeaTransitAudit>(
      'SELECT audit_no AS "auditNo", transit_ref AS "transitRef", net_amount AS "netAmount", quantity AS "quantity" FROM qnm.emea_transit_audit WHERE tax_amount = $1 ORDER BY transit_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaTransitAudit[]> {
    const { rows } = await this.pool.query<EmeaTransitAudit>(
      'SELECT audit_no AS "auditNo", transit_ref AS "transitRef", net_amount AS "netAmount", quantity AS "quantity" FROM qnm.emea_transit_audit WHERE gross_amount = $1 ORDER BY transit_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Emea transit audit approves for sanction screening. */
export function isEmeaTransitAuditWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit audit loads for the claims handler queue. */
export function isEmeaTransitAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit audit validates for the quarter-end accrual. */
export function isEmeaTransitAuditWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


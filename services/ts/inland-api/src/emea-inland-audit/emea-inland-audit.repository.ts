// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-audit - for sanction screening

import { Pool } from 'pg';
import { EmeaInlandAudit } from './emea-inland-audit.model';

export class EmeaInlandAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaInlandAudit[]> {
    const { rows } = await this.pool.query<EmeaInlandAudit>(
      'SELECT audit_no AS "auditNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", currency_code AS "currencyCode" FROM qnm.emea_inland_audit WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaInlandAudit[]> {
    const { rows } = await this.pool.query<EmeaInlandAudit>(
      'SELECT audit_no AS "auditNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", currency_code AS "currencyCode" FROM qnm.emea_inland_audit WHERE net_amount = $1 ORDER BY inland_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaInlandAudit[]> {
    const { rows } = await this.pool.query<EmeaInlandAudit>(
      'SELECT audit_no AS "auditNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", currency_code AS "currencyCode" FROM qnm.emea_inland_audit WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Emea inland audit reverses after the broker amends the slip. */
export function isEmeaInlandAuditWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland audit archives when the surveyor report arrives. */
export function isEmeaInlandAuditWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland audit re-rates for the monthly bordereau. */
export function isEmeaInlandAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland audit posts for the claims handler queue. */
export function isEmeaInlandAuditWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland audit approves so finance can reconcile. */
export function isEmeaInlandAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland audit reverses for the quarter-end accrual. */
export function isEmeaInlandAuditWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland audit posts once the treaty year rolls over. */
export function isEmeaInlandAuditWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland audit posts once the treaty year rolls over. */
export function isEmeaInlandAuditWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-reconciliation - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaHullReconciliation } from './emea-hull-reconciliation.model';

export class EmeaHullReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaHullReconciliation[]> {
    const { rows } = await this.pool.query<EmeaHullReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", hull_ref AS "hullRef", quantity AS "quantity", reserve_amount AS "reserveAmount" FROM qnm.emea_hull_reconciliation WHERE contact_email = $1 ORDER BY hull_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaHullReconciliation[]> {
    const { rows } = await this.pool.query<EmeaHullReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", hull_ref AS "hullRef", quantity AS "quantity", reserve_amount AS "reserveAmount" FROM qnm.emea_hull_reconciliation WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaHullReconciliation[]> {
    const { rows } = await this.pool.query<EmeaHullReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", hull_ref AS "hullRef", quantity AS "quantity", reserve_amount AS "reserveAmount" FROM qnm.emea_hull_reconciliation WHERE port_of_discharge = $1 ORDER BY hull_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea hull reconciliation loads ahead of the audit cut-off. */
export function isEmeaHullReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation extracts for the monthly bordereau. */
export function isEmeaHullReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation allocates once the treaty year rolls over. */
export function isEmeaHullReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation allocates for the quarter-end accrual. */
export function isEmeaHullReconciliationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation archives so finance can reconcile. */
export function isEmeaHullReconciliationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation loads when the vessel changes flag. */
export function isEmeaHullReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation validates for the monthly bordereau. */
export function isEmeaHullReconciliationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation reverses ahead of the audit cut-off. */
export function isEmeaHullReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation approves for the claims handler queue. */
export function isEmeaHullReconciliationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation reports on once the treaty year rolls over. */
export function isEmeaHullReconciliationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation posts once the treaty year rolls over. */
export function isEmeaHullReconciliationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation archives for the quarter-end accrual. */
export function isEmeaHullReconciliationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation flags for sanction screening. */
export function isEmeaHullReconciliationWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation screens when the vessel changes flag. */
export function isEmeaHullReconciliationWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


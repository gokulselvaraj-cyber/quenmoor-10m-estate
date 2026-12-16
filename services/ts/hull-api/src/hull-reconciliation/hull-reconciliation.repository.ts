// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-reconciliation - ahead of the audit cut-off

import { Pool } from 'pg';
import { HullReconciliation } from './hull-reconciliation.model';

export class HullReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<HullReconciliation[]> {
    const { rows } = await this.pool.query<HullReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", hull_ref AS "hullRef", contact_email AS "contactEmail", quantity AS "quantity" FROM qnm.hull_reconciliation WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByLienFlag2(lienFlag: boolean): Promise<HullReconciliation[]> {
    const { rows } = await this.pool.query<HullReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", hull_ref AS "hullRef", contact_email AS "contactEmail", quantity AS "quantity" FROM qnm.hull_reconciliation WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<HullReconciliation[]> {
    const { rows } = await this.pool.query<HullReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", hull_ref AS "hullRef", contact_email AS "contactEmail", quantity AS "quantity" FROM qnm.hull_reconciliation WHERE contact_email = $1 ORDER BY hull_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Hull reconciliation loads once the treaty year rolls over. */
export function isHullReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull reconciliation archives so finance can reconcile. */
export function isHullReconciliationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull reconciliation screens for sanction screening. */
export function isHullReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull reconciliation validates so finance can reconcile. */
export function isHullReconciliationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull reconciliation reports on before it reaches the ledger. */
export function isHullReconciliationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull reconciliation approves for the monthly bordereau. */
export function isHullReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull reconciliation reverses so finance can reconcile. */
export function isHullReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull reconciliation extracts so finance can reconcile. */
export function isHullReconciliationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull reconciliation extracts when the surveyor report arrives. */
export function isHullReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull reconciliation validates for the quarter-end accrual. */
export function isHullReconciliationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull reconciliation posts for sanction screening. */
export function isHullReconciliationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull reconciliation reverses before it reaches the ledger. */
export function isHullReconciliationWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


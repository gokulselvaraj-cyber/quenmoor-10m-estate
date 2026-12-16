// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-reconciliation - ahead of the audit cut-off

import { Pool } from 'pg';
import { TransitReconciliation } from './transit-reconciliation.model';

export class TransitReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<TransitReconciliation[]> {
    const { rows } = await this.pool.query<TransitReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", transit_ref AS "transitRef", contact_email AS "contactEmail", voyage_ref AS "voyageRef" FROM qnm.transit_reconciliation WHERE port_of_loading = $1 ORDER BY transit_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<TransitReconciliation[]> {
    const { rows } = await this.pool.query<TransitReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", transit_ref AS "transitRef", contact_email AS "contactEmail", voyage_ref AS "voyageRef" FROM qnm.transit_reconciliation WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<TransitReconciliation[]> {
    const { rows } = await this.pool.query<TransitReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", transit_ref AS "transitRef", contact_email AS "contactEmail", voyage_ref AS "voyageRef" FROM qnm.transit_reconciliation WHERE cargo_class = $1 ORDER BY transit_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Transit reconciliation allocates so finance can reconcile. */
export function isTransitReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit reconciliation enriches so finance can reconcile. */
export function isTransitReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit reconciliation enriches when the surveyor report arrives. */
export function isTransitReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit reconciliation screens after the broker amends the slip. */
export function isTransitReconciliationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit reconciliation allocates so finance can reconcile. */
export function isTransitReconciliationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit reconciliation archives for the quarter-end accrual. */
export function isTransitReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit reconciliation archives before it reaches the ledger. */
export function isTransitReconciliationWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit reconciliation flags for the quarter-end accrual. */
export function isTransitReconciliationWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit reconciliation reconciles once the treaty year rolls over. */
export function isTransitReconciliationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit reconciliation reconciles for sanction screening. */
export function isTransitReconciliationWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit reconciliation loads for sanction screening. */
export function isTransitReconciliationWithinTolerance7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit reconciliation validates once the treaty year rolls over. */
export function isTransitReconciliationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


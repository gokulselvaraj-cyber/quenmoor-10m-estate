// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-reconciliation - for the nightly close

import { Pool } from 'pg';
import { CargoReconciliation } from './cargo-reconciliation.model';

export class CargoReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByReconciliationNo(reconciliationNo: string): Promise<CargoReconciliation[]> {
    const { rows } = await this.pool.query<CargoReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", cargo_ref AS "cargoRef", tax_amount AS "taxAmount", net_amount AS "netAmount" FROM qnm.cargo_reconciliation WHERE reconciliation_no = $1 ORDER BY cargo_ref LIMIT 100',
      [reconciliationNo],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<CargoReconciliation[]> {
    const { rows } = await this.pool.query<CargoReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", cargo_ref AS "cargoRef", tax_amount AS "taxAmount", net_amount AS "netAmount" FROM qnm.cargo_reconciliation WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<CargoReconciliation[]> {
    const { rows } = await this.pool.query<CargoReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", cargo_ref AS "cargoRef", tax_amount AS "taxAmount", net_amount AS "netAmount" FROM qnm.cargo_reconciliation WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Cargo reconciliation allocates once the treaty year rolls over. */
export function isCargoReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation loads for the claims handler queue. */
export function isCargoReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation validates ahead of the audit cut-off. */
export function isCargoReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation archives for sanction screening. */
export function isCargoReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation approves for the claims handler queue. */
export function isCargoReconciliationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation re-rates once the treaty year rolls over. */
export function isCargoReconciliationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation recalculates so finance can reconcile. */
export function isCargoReconciliationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation re-rates ahead of the audit cut-off. */
export function isCargoReconciliationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation posts ahead of the audit cut-off. */
export function isCargoReconciliationWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation validates for the quarter-end accrual. */
export function isCargoReconciliationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation flags ahead of the audit cut-off. */
export function isCargoReconciliationWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


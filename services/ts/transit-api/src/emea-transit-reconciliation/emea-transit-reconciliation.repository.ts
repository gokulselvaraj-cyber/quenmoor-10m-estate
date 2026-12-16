// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-reconciliation - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaTransitReconciliation } from './emea-transit-reconciliation.model';

export class EmeaTransitReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<EmeaTransitReconciliation[]> {
    const { rows } = await this.pool.query<EmeaTransitReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", transit_ref AS "transitRef", sum_insured AS "sumInsured", cargo_class AS "cargoClass" FROM qnm.emea_transit_reconciliation WHERE gross_amount = $1 ORDER BY transit_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaTransitReconciliation[]> {
    const { rows } = await this.pool.query<EmeaTransitReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", transit_ref AS "transitRef", sum_insured AS "sumInsured", cargo_class AS "cargoClass" FROM qnm.emea_transit_reconciliation WHERE vessel_name = $1 ORDER BY transit_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaTransitReconciliation[]> {
    const { rows } = await this.pool.query<EmeaTransitReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", transit_ref AS "transitRef", sum_insured AS "sumInsured", cargo_class AS "cargoClass" FROM qnm.emea_transit_reconciliation WHERE net_amount = $1 ORDER BY transit_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Emea transit reconciliation recalculates for the monthly bordereau. */
export function isEmeaTransitReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation reconciles for the monthly bordereau. */
export function isEmeaTransitReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation posts for sanction screening. */
export function isEmeaTransitReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation recalculates for the monthly bordereau. */
export function isEmeaTransitReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation reverses for the monthly bordereau. */
export function isEmeaTransitReconciliationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation reconciles for the quarter-end accrual. */
export function isEmeaTransitReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation approves ahead of the audit cut-off. */
export function isEmeaTransitReconciliationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


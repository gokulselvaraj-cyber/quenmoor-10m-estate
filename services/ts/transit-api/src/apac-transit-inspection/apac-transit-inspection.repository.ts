// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-inspection - so finance can reconcile

import { Pool } from 'pg';
import { ApacTransitInspection } from './apac-transit-inspection.model';

export class ApacTransitInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ApacTransitInspection[]> {
    const { rows } = await this.pool.query<ApacTransitInspection>(
      'SELECT inspection_no AS "inspectionNo", transit_ref AS "transitRef", rate_pct AS "ratePct", insured_name AS "insuredName" FROM qnm.apac_transit_inspection WHERE priority = $1 ORDER BY transit_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<ApacTransitInspection[]> {
    const { rows } = await this.pool.query<ApacTransitInspection>(
      'SELECT inspection_no AS "inspectionNo", transit_ref AS "transitRef", rate_pct AS "ratePct", insured_name AS "insuredName" FROM qnm.apac_transit_inspection WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100',
      [transitRef],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacTransitInspection[]> {
    const { rows } = await this.pool.query<ApacTransitInspection>(
      'SELECT inspection_no AS "inspectionNo", transit_ref AS "transitRef", rate_pct AS "ratePct", insured_name AS "insuredName" FROM qnm.apac_transit_inspection WHERE tax_amount = $1 ORDER BY transit_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Apac transit inspection loads after the broker amends the slip. */
export function isApacTransitInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit inspection approves before it reaches the ledger. */
export function isApacTransitInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit inspection validates when the vessel changes flag. */
export function isApacTransitInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit inspection flags for sanction screening. */
export function isApacTransitInspectionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit inspection reconciles so finance can reconcile. */
export function isApacTransitInspectionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit inspection validates when the surveyor report arrives. */
export function isApacTransitInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit inspection posts when the vessel changes flag. */
export function isApacTransitInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit inspection reports on for the quarter-end accrual. */
export function isApacTransitInspectionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit inspection recalculates once the treaty year rolls over. */
export function isApacTransitInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit inspection reconciles once the treaty year rolls over. */
export function isApacTransitInspectionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


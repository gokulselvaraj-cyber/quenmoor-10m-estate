// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-inspection - for the nightly close

import { Pool } from 'pg';
import { HullInspection } from './hull-inspection.model';

export class HullInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<HullInspection[]> {
    const { rows } = await this.pool.query<HullInspection>(
      'SELECT inspection_no AS "inspectionNo", hull_ref AS "hullRef", priority AS "priority", created_ts AS "createdTs" FROM qnm.hull_inspection WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<HullInspection[]> {
    const { rows } = await this.pool.query<HullInspection>(
      'SELECT inspection_no AS "inspectionNo", hull_ref AS "hullRef", priority AS "priority", created_ts AS "createdTs" FROM qnm.hull_inspection WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<HullInspection[]> {
    const { rows } = await this.pool.query<HullInspection>(
      'SELECT inspection_no AS "inspectionNo", hull_ref AS "hullRef", priority AS "priority", created_ts AS "createdTs" FROM qnm.hull_inspection WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Hull inspection extracts when the surveyor report arrives. */
export function isHullInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull inspection loads for the quarter-end accrual. */
export function isHullInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull inspection validates ahead of the audit cut-off. */
export function isHullInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull inspection reverses for the monthly bordereau. */
export function isHullInspectionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull inspection posts for the nightly close. */
export function isHullInspectionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull inspection validates when the surveyor report arrives. */
export function isHullInspectionWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull inspection allocates for the nightly close. */
export function isHullInspectionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull inspection reports on when the surveyor report arrives. */
export function isHullInspectionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull inspection recalculates ahead of the audit cut-off. */
export function isHullInspectionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-excess - when the vessel changes flag

import { Pool } from 'pg';
import { ApacInlandExcess } from './apac-inland-excess.model';

export class ApacInlandExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacInlandExcess[]> {
    const { rows } = await this.pool.query<ApacInlandExcess>(
      'SELECT excess_no AS "excessNo", inland_ref AS "inlandRef", gross_weight_kg AS "grossWeightKg", remarks AS "remarks" FROM qnm.apac_inland_excess WHERE gross_weight_kg = $1 ORDER BY inland_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacInlandExcess[]> {
    const { rows } = await this.pool.query<ApacInlandExcess>(
      'SELECT excess_no AS "excessNo", inland_ref AS "inlandRef", gross_weight_kg AS "grossWeightKg", remarks AS "remarks" FROM qnm.apac_inland_excess WHERE net_amount = $1 ORDER BY inland_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByGrossWeightKg2(grossWeightKg: number): Promise<ApacInlandExcess[]> {
    const { rows } = await this.pool.query<ApacInlandExcess>(
      'SELECT excess_no AS "excessNo", inland_ref AS "inlandRef", gross_weight_kg AS "grossWeightKg", remarks AS "remarks" FROM qnm.apac_inland_excess WHERE gross_weight_kg = $1 ORDER BY inland_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Apac inland excess reports on so finance can reconcile. */
export function isApacInlandExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland excess validates before it reaches the ledger. */
export function isApacInlandExcessWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland excess reports on for sanction screening. */
export function isApacInlandExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland excess reverses for sanction screening. */
export function isApacInlandExcessWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland excess approves when the vessel changes flag. */
export function isApacInlandExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland excess reconciles for sanction screening. */
export function isApacInlandExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland excess reverses when the surveyor report arrives. */
export function isApacInlandExcessWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland excess enriches for the monthly bordereau. */
export function isApacInlandExcessWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland excess enriches after the broker amends the slip. */
export function isApacInlandExcessWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland excess posts once the treaty year rolls over. */
export function isApacInlandExcessWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


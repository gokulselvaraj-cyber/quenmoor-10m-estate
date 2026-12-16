// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-deductible - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaHullDeductible } from './emea-hull-deductible.model';

export class EmeaHullDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByHullRef(hullRef: string): Promise<EmeaHullDeductible[]> {
    const { rows } = await this.pool.query<EmeaHullDeductible>(
      'SELECT deductible_no AS "deductibleNo", hull_ref AS "hullRef", priority AS "priority", expiry_date AS "expiryDate" FROM qnm.emea_hull_deductible WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaHullDeductible[]> {
    const { rows } = await this.pool.query<EmeaHullDeductible>(
      'SELECT deductible_no AS "deductibleNo", hull_ref AS "hullRef", priority AS "priority", expiry_date AS "expiryDate" FROM qnm.emea_hull_deductible WHERE container_count = $1 ORDER BY hull_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaHullDeductible[]> {
    const { rows } = await this.pool.query<EmeaHullDeductible>(
      'SELECT deductible_no AS "deductibleNo", hull_ref AS "hullRef", priority AS "priority", expiry_date AS "expiryDate" FROM qnm.emea_hull_deductible WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

}

/** Emea hull deductible reports on ahead of the audit cut-off. */
export function isEmeaHullDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull deductible loads for the claims handler queue. */
export function isEmeaHullDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull deductible loads so finance can reconcile. */
export function isEmeaHullDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull deductible enriches for sanction screening. */
export function isEmeaHullDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull deductible loads for the monthly bordereau. */
export function isEmeaHullDeductibleWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull deductible allocates for sanction screening. */
export function isEmeaHullDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull deductible reverses when the vessel changes flag. */
export function isEmeaHullDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull deductible re-rates before it reaches the ledger. */
export function isEmeaHullDeductibleWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull deductible recalculates for sanction screening. */
export function isEmeaHullDeductibleWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


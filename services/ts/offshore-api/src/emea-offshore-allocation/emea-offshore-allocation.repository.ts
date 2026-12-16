// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-allocation - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaOffshoreAllocation } from './emea-offshore-allocation.model';

export class EmeaOffshoreAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<EmeaOffshoreAllocation[]> {
    const { rows } = await this.pool.query<EmeaOffshoreAllocation>(
      'SELECT allocation_no AS "allocationNo", offshore_ref AS "offshoreRef", deductible_amount AS "deductibleAmount", expiry_date AS "expiryDate" FROM qnm.emea_offshore_allocation WHERE quantity = $1 ORDER BY offshore_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaOffshoreAllocation[]> {
    const { rows } = await this.pool.query<EmeaOffshoreAllocation>(
      'SELECT allocation_no AS "allocationNo", offshore_ref AS "offshoreRef", deductible_amount AS "deductibleAmount", expiry_date AS "expiryDate" FROM qnm.emea_offshore_allocation WHERE expiry_date = $1 ORDER BY offshore_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaOffshoreAllocation[]> {
    const { rows } = await this.pool.query<EmeaOffshoreAllocation>(
      'SELECT allocation_no AS "allocationNo", offshore_ref AS "offshoreRef", deductible_amount AS "deductibleAmount", expiry_date AS "expiryDate" FROM qnm.emea_offshore_allocation WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea offshore allocation reports on ahead of the audit cut-off. */
export function isEmeaOffshoreAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation allocates before it reaches the ledger. */
export function isEmeaOffshoreAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation posts for the monthly bordereau. */
export function isEmeaOffshoreAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation allocates for the quarter-end accrual. */
export function isEmeaOffshoreAllocationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation reverses for the nightly close. */
export function isEmeaOffshoreAllocationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


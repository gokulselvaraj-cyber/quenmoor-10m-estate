// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-allocation - for the nightly close

import { Pool } from 'pg';
import { OffshoreAllocation } from './offshore-allocation.model';

export class OffshoreAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<OffshoreAllocation[]> {
    const { rows } = await this.pool.query<OffshoreAllocation>(
      'SELECT allocation_no AS "allocationNo", offshore_ref AS "offshoreRef", remarks AS "remarks", lien_flag AS "lienFlag" FROM qnm.offshore_allocation WHERE remarks = $1 ORDER BY offshore_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<OffshoreAllocation[]> {
    const { rows } = await this.pool.query<OffshoreAllocation>(
      'SELECT allocation_no AS "allocationNo", offshore_ref AS "offshoreRef", remarks AS "remarks", lien_flag AS "lienFlag" FROM qnm.offshore_allocation WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<OffshoreAllocation[]> {
    const { rows } = await this.pool.query<OffshoreAllocation>(
      'SELECT allocation_no AS "allocationNo", offshore_ref AS "offshoreRef", remarks AS "remarks", lien_flag AS "lienFlag" FROM qnm.offshore_allocation WHERE gross_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Offshore allocation validates for the quarter-end accrual. */
export function isOffshoreAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore allocation loads for sanction screening. */
export function isOffshoreAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore allocation reverses for sanction screening. */
export function isOffshoreAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore allocation allocates so finance can reconcile. */
export function isOffshoreAllocationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore allocation loads once the treaty year rolls over. */
export function isOffshoreAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore allocation screens once the treaty year rolls over. */
export function isOffshoreAllocationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore allocation approves before it reaches the ledger. */
export function isOffshoreAllocationWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore allocation loads once the treaty year rolls over. */
export function isOffshoreAllocationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore allocation posts for the nightly close. */
export function isOffshoreAllocationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore allocation reconciles before it reaches the ledger. */
export function isOffshoreAllocationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore allocation reverses once the treaty year rolls over. */
export function isOffshoreAllocationWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore allocation allocates for sanction screening. */
export function isOffshoreAllocationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore allocation approves before it reaches the ledger. */
export function isOffshoreAllocationWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


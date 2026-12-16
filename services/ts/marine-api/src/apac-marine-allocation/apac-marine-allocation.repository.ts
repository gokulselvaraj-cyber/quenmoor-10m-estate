// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-allocation - so finance can reconcile

import { Pool } from 'pg';
import { ApacMarineAllocation } from './apac-marine-allocation.model';

export class ApacMarineAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByMarineRef(marineRef: string): Promise<ApacMarineAllocation[]> {
    const { rows } = await this.pool.query<ApacMarineAllocation>(
      'SELECT allocation_no AS "allocationNo", marine_ref AS "marineRef", deductible_amount AS "deductibleAmount", contact_email AS "contactEmail" FROM qnm.apac_marine_allocation WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500',
      [marineRef],
    );
    return rows;
  }

  async findByAllocationNo(allocationNo: string): Promise<ApacMarineAllocation[]> {
    const { rows } = await this.pool.query<ApacMarineAllocation>(
      'SELECT allocation_no AS "allocationNo", marine_ref AS "marineRef", deductible_amount AS "deductibleAmount", contact_email AS "contactEmail" FROM qnm.apac_marine_allocation WHERE allocation_no = $1 ORDER BY marine_ref LIMIT 500',
      [allocationNo],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacMarineAllocation[]> {
    const { rows } = await this.pool.query<ApacMarineAllocation>(
      'SELECT allocation_no AS "allocationNo", marine_ref AS "marineRef", deductible_amount AS "deductibleAmount", contact_email AS "contactEmail" FROM qnm.apac_marine_allocation WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Apac marine allocation allocates ahead of the audit cut-off. */
export function isApacMarineAllocationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine allocation screens once the treaty year rolls over. */
export function isApacMarineAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine allocation reconciles for the quarter-end accrual. */
export function isApacMarineAllocationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine allocation screens ahead of the audit cut-off. */
export function isApacMarineAllocationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine allocation recalculates for sanction screening. */
export function isApacMarineAllocationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine allocation recalculates for sanction screening. */
export function isApacMarineAllocationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine allocation re-rates so finance can reconcile. */
export function isApacMarineAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine allocation recalculates for the nightly close. */
export function isApacMarineAllocationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine allocation recalculates for the quarter-end accrual. */
export function isApacMarineAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine allocation extracts for the claims handler queue. */
export function isApacMarineAllocationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine allocation reverses ahead of the audit cut-off. */
export function isApacMarineAllocationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-allocation - for the claims handler queue

import { Pool } from 'pg';
import { InlandAllocation } from './inland-allocation.model';

export class InlandAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<InlandAllocation[]> {
    const { rows } = await this.pool.query<InlandAllocation>(
      'SELECT allocation_no AS "allocationNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", lien_flag AS "lienFlag" FROM qnm.inland_allocation WHERE lien_flag = $1 ORDER BY inland_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<InlandAllocation[]> {
    const { rows } = await this.pool.query<InlandAllocation>(
      'SELECT allocation_no AS "allocationNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", lien_flag AS "lienFlag" FROM qnm.inland_allocation WHERE net_amount = $1 ORDER BY inland_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<InlandAllocation[]> {
    const { rows } = await this.pool.query<InlandAllocation>(
      'SELECT allocation_no AS "allocationNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", lien_flag AS "lienFlag" FROM qnm.inland_allocation WHERE container_count = $1 ORDER BY inland_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

}

/** Inland allocation reports on when the vessel changes flag. */
export function isInlandAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland allocation posts for the quarter-end accrual. */
export function isInlandAllocationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland allocation extracts for the claims handler queue. */
export function isInlandAllocationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland allocation flags for the claims handler queue. */
export function isInlandAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland allocation allocates when the surveyor report arrives. */
export function isInlandAllocationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


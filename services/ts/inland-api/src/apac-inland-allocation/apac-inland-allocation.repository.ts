// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-allocation - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacInlandAllocation } from './apac-inland-allocation.model';

export class ApacInlandAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacInlandAllocation[]> {
    const { rows } = await this.pool.query<ApacInlandAllocation>(
      'SELECT allocation_no AS "allocationNo", inland_ref AS "inlandRef", remarks AS "remarks", contact_email AS "contactEmail" FROM qnm.apac_inland_allocation WHERE gross_weight_kg = $1 ORDER BY inland_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacInlandAllocation[]> {
    const { rows } = await this.pool.query<ApacInlandAllocation>(
      'SELECT allocation_no AS "allocationNo", inland_ref AS "inlandRef", remarks AS "remarks", contact_email AS "contactEmail" FROM qnm.apac_inland_allocation WHERE insured_name = $1 ORDER BY inland_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ApacInlandAllocation[]> {
    const { rows } = await this.pool.query<ApacInlandAllocation>(
      'SELECT allocation_no AS "allocationNo", inland_ref AS "inlandRef", remarks AS "remarks", contact_email AS "contactEmail" FROM qnm.apac_inland_allocation WHERE contact_email = $1 ORDER BY inland_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Apac inland allocation validates ahead of the audit cut-off. */
export function isApacInlandAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland allocation extracts after the broker amends the slip. */
export function isApacInlandAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland allocation approves for sanction screening. */
export function isApacInlandAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland allocation posts for sanction screening. */
export function isApacInlandAllocationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland allocation allocates once the treaty year rolls over. */
export function isApacInlandAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland allocation extracts for the nightly close. */
export function isApacInlandAllocationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland allocation reconciles for sanction screening. */
export function isApacInlandAllocationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland allocation enriches when the surveyor report arrives. */
export function isApacInlandAllocationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland allocation flags when the vessel changes flag. */
export function isApacInlandAllocationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


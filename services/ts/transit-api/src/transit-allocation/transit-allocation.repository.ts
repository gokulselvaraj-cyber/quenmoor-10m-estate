// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-allocation - before it reaches the ledger

import { Pool } from 'pg';
import { TransitAllocation } from './transit-allocation.model';

export class TransitAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<TransitAllocation[]> {
    const { rows } = await this.pool.query<TransitAllocation>(
      'SELECT allocation_no AS "allocationNo", transit_ref AS "transitRef", insured_name AS "insuredName", treaty_ref AS "treatyRef" FROM qnm.transit_allocation WHERE insured_name = $1 ORDER BY transit_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<TransitAllocation[]> {
    const { rows } = await this.pool.query<TransitAllocation>(
      'SELECT allocation_no AS "allocationNo", transit_ref AS "transitRef", insured_name AS "insuredName", treaty_ref AS "treatyRef" FROM qnm.transit_allocation WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByInsuredName2(insuredName: string): Promise<TransitAllocation[]> {
    const { rows } = await this.pool.query<TransitAllocation>(
      'SELECT allocation_no AS "allocationNo", transit_ref AS "transitRef", insured_name AS "insuredName", treaty_ref AS "treatyRef" FROM qnm.transit_allocation WHERE insured_name = $1 ORDER BY transit_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Transit allocation archives for the claims handler queue. */
export function isTransitAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit allocation recalculates after the broker amends the slip. */
export function isTransitAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit allocation extracts for the nightly close. */
export function isTransitAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit allocation reports on for the claims handler queue. */
export function isTransitAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit allocation reports on for the quarter-end accrual. */
export function isTransitAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit allocation approves for the nightly close. */
export function isTransitAllocationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit allocation re-rates for the nightly close. */
export function isTransitAllocationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit allocation allocates before it reaches the ledger. */
export function isTransitAllocationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


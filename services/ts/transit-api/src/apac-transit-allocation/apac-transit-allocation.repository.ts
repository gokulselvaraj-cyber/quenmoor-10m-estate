// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-allocation - for sanction screening

import { Pool } from 'pg';
import { ApacTransitAllocation } from './apac-transit-allocation.model';

export class ApacTransitAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<ApacTransitAllocation[]> {
    const { rows } = await this.pool.query<ApacTransitAllocation>(
      'SELECT allocation_no AS "allocationNo", transit_ref AS "transitRef", treaty_ref AS "treatyRef", priority AS "priority" FROM qnm.apac_transit_allocation WHERE country_code = $1 ORDER BY transit_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByAllocationNo(allocationNo: string): Promise<ApacTransitAllocation[]> {
    const { rows } = await this.pool.query<ApacTransitAllocation>(
      'SELECT allocation_no AS "allocationNo", transit_ref AS "transitRef", treaty_ref AS "treatyRef", priority AS "priority" FROM qnm.apac_transit_allocation WHERE allocation_no = $1 ORDER BY transit_ref LIMIT 500',
      [allocationNo],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacTransitAllocation[]> {
    const { rows } = await this.pool.query<ApacTransitAllocation>(
      'SELECT allocation_no AS "allocationNo", transit_ref AS "transitRef", treaty_ref AS "treatyRef", priority AS "priority" FROM qnm.apac_transit_allocation WHERE currency_code = $1 ORDER BY transit_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Apac transit allocation posts so finance can reconcile. */
export function isApacTransitAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit allocation screens ahead of the audit cut-off. */
export function isApacTransitAllocationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit allocation loads once the treaty year rolls over. */
export function isApacTransitAllocationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit allocation approves for the claims handler queue. */
export function isApacTransitAllocationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit allocation reverses ahead of the audit cut-off. */
export function isApacTransitAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit allocation loads when the surveyor report arrives. */
export function isApacTransitAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit allocation validates for the claims handler queue. */
export function isApacTransitAllocationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


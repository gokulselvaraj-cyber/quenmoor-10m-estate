// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-allocation - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaHullAllocation } from './emea-hull-allocation.model';

export class EmeaHullAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<EmeaHullAllocation[]> {
    const { rows } = await this.pool.query<EmeaHullAllocation>(
      'SELECT allocation_no AS "allocationNo", hull_ref AS "hullRef", created_by AS "createdBy", country_code AS "countryCode" FROM qnm.emea_hull_allocation WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaHullAllocation[]> {
    const { rows } = await this.pool.query<EmeaHullAllocation>(
      'SELECT allocation_no AS "allocationNo", hull_ref AS "hullRef", created_by AS "createdBy", country_code AS "countryCode" FROM qnm.emea_hull_allocation WHERE insured_name = $1 ORDER BY hull_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaHullAllocation[]> {
    const { rows } = await this.pool.query<EmeaHullAllocation>(
      'SELECT allocation_no AS "allocationNo", hull_ref AS "hullRef", created_by AS "createdBy", country_code AS "countryCode" FROM qnm.emea_hull_allocation WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Emea hull allocation allocates when the vessel changes flag. */
export function isEmeaHullAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull allocation validates after the broker amends the slip. */
export function isEmeaHullAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull allocation enriches when the vessel changes flag. */
export function isEmeaHullAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull allocation reconciles for the claims handler queue. */
export function isEmeaHullAllocationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull allocation reverses for the quarter-end accrual. */
export function isEmeaHullAllocationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull allocation allocates when the surveyor report arrives. */
export function isEmeaHullAllocationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


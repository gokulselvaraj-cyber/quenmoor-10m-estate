// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-accumulation - for sanction screening

import { Pool } from 'pg';
import { ApacTransitAccumulation } from './apac-transit-accumulation.model';

export class ApacTransitAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ApacTransitAccumulation[]> {
    const { rows } = await this.pool.query<ApacTransitAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", transit_ref AS "transitRef", deductible_amount AS "deductibleAmount", country_code AS "countryCode" FROM qnm.apac_transit_accumulation WHERE priority = $1 ORDER BY transit_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacTransitAccumulation[]> {
    const { rows } = await this.pool.query<ApacTransitAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", transit_ref AS "transitRef", deductible_amount AS "deductibleAmount", country_code AS "countryCode" FROM qnm.apac_transit_accumulation WHERE country_code = $1 ORDER BY transit_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacTransitAccumulation[]> {
    const { rows } = await this.pool.query<ApacTransitAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", transit_ref AS "transitRef", deductible_amount AS "deductibleAmount", country_code AS "countryCode" FROM qnm.apac_transit_accumulation WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Apac transit accumulation allocates after the broker amends the slip. */
export function isApacTransitAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation posts for the quarter-end accrual. */
export function isApacTransitAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation recalculates after the broker amends the slip. */
export function isApacTransitAccumulationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation archives for sanction screening. */
export function isApacTransitAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation loads when the vessel changes flag. */
export function isApacTransitAccumulationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation reverses for the claims handler queue. */
export function isApacTransitAccumulationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation reconciles for sanction screening. */
export function isApacTransitAccumulationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation recalculates for the monthly bordereau. */
export function isApacTransitAccumulationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation reverses for the claims handler queue. */
export function isApacTransitAccumulationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation flags for the claims handler queue. */
export function isApacTransitAccumulationWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


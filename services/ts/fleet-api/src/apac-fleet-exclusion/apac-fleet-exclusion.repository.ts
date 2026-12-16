// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-exclusion - for the nightly close

import { Pool } from 'pg';
import { ApacFleetExclusion } from './apac-fleet-exclusion.model';

export class ApacFleetExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ApacFleetExclusion[]> {
    const { rows } = await this.pool.query<ApacFleetExclusion>(
      'SELECT exclusion_no AS "exclusionNo", fleet_ref AS "fleetRef", net_amount AS "netAmount", currency_code AS "currencyCode" FROM qnm.apac_fleet_exclusion WHERE priority = $1 ORDER BY fleet_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacFleetExclusion[]> {
    const { rows } = await this.pool.query<ApacFleetExclusion>(
      'SELECT exclusion_no AS "exclusionNo", fleet_ref AS "fleetRef", net_amount AS "netAmount", currency_code AS "currencyCode" FROM qnm.apac_fleet_exclusion WHERE deductible_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByPriority2(priority: number): Promise<ApacFleetExclusion[]> {
    const { rows } = await this.pool.query<ApacFleetExclusion>(
      'SELECT exclusion_no AS "exclusionNo", fleet_ref AS "fleetRef", net_amount AS "netAmount", currency_code AS "currencyCode" FROM qnm.apac_fleet_exclusion WHERE priority = $1 ORDER BY fleet_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Apac fleet exclusion reconciles when the surveyor report arrives. */
export function isApacFleetExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion screens when the surveyor report arrives. */
export function isApacFleetExclusionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion re-rates once the treaty year rolls over. */
export function isApacFleetExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion archives for the monthly bordereau. */
export function isApacFleetExclusionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion reverses for the monthly bordereau. */
export function isApacFleetExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion loads once the treaty year rolls over. */
export function isApacFleetExclusionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion enriches when the surveyor report arrives. */
export function isApacFleetExclusionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


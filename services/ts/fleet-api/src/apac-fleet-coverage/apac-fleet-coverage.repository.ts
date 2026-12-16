// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-coverage - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacFleetCoverage } from './apac-fleet-coverage.model';

export class ApacFleetCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacFleetCoverage[]> {
    const { rows } = await this.pool.query<ApacFleetCoverage>(
      'SELECT coverage_no AS "coverageNo", fleet_ref AS "fleetRef", gross_weight_kg AS "grossWeightKg", contact_email AS "contactEmail" FROM qnm.apac_fleet_coverage WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacFleetCoverage[]> {
    const { rows } = await this.pool.query<ApacFleetCoverage>(
      'SELECT coverage_no AS "coverageNo", fleet_ref AS "fleetRef", gross_weight_kg AS "grossWeightKg", contact_email AS "contactEmail" FROM qnm.apac_fleet_coverage WHERE status_code = $1 ORDER BY fleet_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacFleetCoverage[]> {
    const { rows } = await this.pool.query<ApacFleetCoverage>(
      'SELECT coverage_no AS "coverageNo", fleet_ref AS "fleetRef", gross_weight_kg AS "grossWeightKg", contact_email AS "contactEmail" FROM qnm.apac_fleet_coverage WHERE quantity = $1 ORDER BY fleet_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Apac fleet coverage allocates after the broker amends the slip. */
export function isApacFleetCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage reports on for the quarter-end accrual. */
export function isApacFleetCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage posts for the nightly close. */
export function isApacFleetCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage extracts so finance can reconcile. */
export function isApacFleetCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage extracts after the broker amends the slip. */
export function isApacFleetCoverageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage enriches for the nightly close. */
export function isApacFleetCoverageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage extracts for the monthly bordereau. */
export function isApacFleetCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage reverses when the vessel changes flag. */
export function isApacFleetCoverageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage posts for the monthly bordereau. */
export function isApacFleetCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage approves for the quarter-end accrual. */
export function isApacFleetCoverageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage allocates after the broker amends the slip. */
export function isApacFleetCoverageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


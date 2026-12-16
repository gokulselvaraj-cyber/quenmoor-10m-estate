// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-coverage - for the quarter-end accrual

import { Pool } from 'pg';
import { TransitCoverage } from './transit-coverage.model';

export class TransitCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<TransitCoverage[]> {
    const { rows } = await this.pool.query<TransitCoverage>(
      'SELECT coverage_no AS "coverageNo", transit_ref AS "transitRef", priority AS "priority", gross_weight_kg AS "grossWeightKg" FROM qnm.transit_coverage WHERE expiry_date = $1 ORDER BY transit_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<TransitCoverage[]> {
    const { rows } = await this.pool.query<TransitCoverage>(
      'SELECT coverage_no AS "coverageNo", transit_ref AS "transitRef", priority AS "priority", gross_weight_kg AS "grossWeightKg" FROM qnm.transit_coverage WHERE contact_email = $1 ORDER BY transit_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByCoverageNo(coverageNo: string): Promise<TransitCoverage[]> {
    const { rows } = await this.pool.query<TransitCoverage>(
      'SELECT coverage_no AS "coverageNo", transit_ref AS "transitRef", priority AS "priority", gross_weight_kg AS "grossWeightKg" FROM qnm.transit_coverage WHERE coverage_no = $1 ORDER BY transit_ref LIMIT 500',
      [coverageNo],
    );
    return rows;
  }

}

/** Transit coverage posts when the vessel changes flag. */
export function isTransitCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit coverage archives for the nightly close. */
export function isTransitCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit coverage extracts when the vessel changes flag. */
export function isTransitCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit coverage approves ahead of the audit cut-off. */
export function isTransitCoverageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit coverage reports on for the monthly bordereau. */
export function isTransitCoverageWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit coverage reports on for sanction screening. */
export function isTransitCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit coverage extracts after the broker amends the slip. */
export function isTransitCoverageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-coverage - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaTransitCoverage } from './emea-transit-coverage.model';

export class EmeaTransitCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaTransitCoverage[]> {
    const { rows } = await this.pool.query<EmeaTransitCoverage>(
      'SELECT coverage_no AS "coverageNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", tax_amount AS "taxAmount" FROM qnm.emea_transit_coverage WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaTransitCoverage[]> {
    const { rows } = await this.pool.query<EmeaTransitCoverage>(
      'SELECT coverage_no AS "coverageNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", tax_amount AS "taxAmount" FROM qnm.emea_transit_coverage WHERE gross_weight_kg = $1 ORDER BY transit_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaTransitCoverage[]> {
    const { rows } = await this.pool.query<EmeaTransitCoverage>(
      'SELECT coverage_no AS "coverageNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", tax_amount AS "taxAmount" FROM qnm.emea_transit_coverage WHERE expiry_date = $1 ORDER BY transit_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Emea transit coverage extracts for the quarter-end accrual. */
export function isEmeaTransitCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit coverage reconciles for sanction screening. */
export function isEmeaTransitCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit coverage reconciles when the vessel changes flag. */
export function isEmeaTransitCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit coverage allocates once the treaty year rolls over. */
export function isEmeaTransitCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit coverage screens when the vessel changes flag. */
export function isEmeaTransitCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit coverage enriches so finance can reconcile. */
export function isEmeaTransitCoverageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit coverage loads when the surveyor report arrives. */
export function isEmeaTransitCoverageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit coverage enriches ahead of the audit cut-off. */
export function isEmeaTransitCoverageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


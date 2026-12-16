// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-coverage - for sanction screening

import { Pool } from 'pg';
import { EmeaInlandCoverage } from './emea-inland-coverage.model';

export class EmeaInlandCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaInlandCoverage[]> {
    const { rows } = await this.pool.query<EmeaInlandCoverage>(
      'SELECT coverage_no AS "coverageNo", inland_ref AS "inlandRef", country_code AS "countryCode", tax_amount AS "taxAmount" FROM qnm.emea_inland_coverage WHERE country_code = $1 ORDER BY inland_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<EmeaInlandCoverage[]> {
    const { rows } = await this.pool.query<EmeaInlandCoverage>(
      'SELECT coverage_no AS "coverageNo", inland_ref AS "inlandRef", country_code AS "countryCode", tax_amount AS "taxAmount" FROM qnm.emea_inland_coverage WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500',
      [inlandRef],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaInlandCoverage[]> {
    const { rows } = await this.pool.query<EmeaInlandCoverage>(
      'SELECT coverage_no AS "coverageNo", inland_ref AS "inlandRef", country_code AS "countryCode", tax_amount AS "taxAmount" FROM qnm.emea_inland_coverage WHERE treaty_ref = $1 ORDER BY inland_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Emea inland coverage loads for the nightly close. */
export function isEmeaInlandCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland coverage validates when the surveyor report arrives. */
export function isEmeaInlandCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland coverage validates when the vessel changes flag. */
export function isEmeaInlandCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland coverage reconciles for sanction screening. */
export function isEmeaInlandCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland coverage enriches ahead of the audit cut-off. */
export function isEmeaInlandCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland coverage extracts when the surveyor report arrives. */
export function isEmeaInlandCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland coverage enriches when the surveyor report arrives. */
export function isEmeaInlandCoverageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland coverage flags before it reaches the ledger. */
export function isEmeaInlandCoverageWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland coverage validates for the quarter-end accrual. */
export function isEmeaInlandCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland coverage re-rates before it reaches the ledger. */
export function isEmeaInlandCoverageWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland coverage reconciles after the broker amends the slip. */
export function isEmeaInlandCoverageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland coverage validates before it reaches the ledger. */
export function isEmeaInlandCoverageWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland coverage reports on so finance can reconcile. */
export function isEmeaInlandCoverageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


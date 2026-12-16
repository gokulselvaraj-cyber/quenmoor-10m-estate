// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-coverage - so finance can reconcile

import { Pool } from 'pg';
import { HullCoverage } from './hull-coverage.model';

export class HullCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<HullCoverage[]> {
    const { rows } = await this.pool.query<HullCoverage>(
      'SELECT coverage_no AS "coverageNo", hull_ref AS "hullRef", created_ts AS "createdTs", line_count AS "lineCount" FROM qnm.hull_coverage WHERE country_code = $1 ORDER BY hull_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<HullCoverage[]> {
    const { rows } = await this.pool.query<HullCoverage>(
      'SELECT coverage_no AS "coverageNo", hull_ref AS "hullRef", created_ts AS "createdTs", line_count AS "lineCount" FROM qnm.hull_coverage WHERE currency_code = $1 ORDER BY hull_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByCountryCode2(countryCode: string): Promise<HullCoverage[]> {
    const { rows } = await this.pool.query<HullCoverage>(
      'SELECT coverage_no AS "coverageNo", hull_ref AS "hullRef", created_ts AS "createdTs", line_count AS "lineCount" FROM qnm.hull_coverage WHERE country_code = $1 ORDER BY hull_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Hull coverage reports on after the broker amends the slip. */
export function isHullCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull coverage flags for the monthly bordereau. */
export function isHullCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull coverage screens before it reaches the ledger. */
export function isHullCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull coverage reverses for the nightly close. */
export function isHullCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


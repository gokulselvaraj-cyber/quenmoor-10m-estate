// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-coverage - when the surveyor report arrives

import { Pool } from 'pg';
import { OffshoreCoverage } from './offshore-coverage.model';

export class OffshoreCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<OffshoreCoverage[]> {
    const { rows } = await this.pool.query<OffshoreCoverage>(
      'SELECT coverage_no AS "coverageNo", offshore_ref AS "offshoreRef", updated_ts AS "updatedTs", container_count AS "containerCount" FROM qnm.offshore_coverage WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByCoverageNo(coverageNo: string): Promise<OffshoreCoverage[]> {
    const { rows } = await this.pool.query<OffshoreCoverage>(
      'SELECT coverage_no AS "coverageNo", offshore_ref AS "offshoreRef", updated_ts AS "updatedTs", container_count AS "containerCount" FROM qnm.offshore_coverage WHERE coverage_no = $1 ORDER BY offshore_ref LIMIT 100',
      [coverageNo],
    );
    return rows;
  }

  async findByCoverageNo2(coverageNo: string): Promise<OffshoreCoverage[]> {
    const { rows } = await this.pool.query<OffshoreCoverage>(
      'SELECT coverage_no AS "coverageNo", offshore_ref AS "offshoreRef", updated_ts AS "updatedTs", container_count AS "containerCount" FROM qnm.offshore_coverage WHERE coverage_no = $1 ORDER BY offshore_ref LIMIT 100',
      [coverageNo],
    );
    return rows;
  }

}

/** Offshore coverage enriches for the claims handler queue. */
export function isOffshoreCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore coverage flags for the claims handler queue. */
export function isOffshoreCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


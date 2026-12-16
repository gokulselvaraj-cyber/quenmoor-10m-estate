// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-coverage - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacStorageCoverage } from './apac-storage-coverage.model';

export class ApacStorageCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCoverageNo(coverageNo: string): Promise<ApacStorageCoverage[]> {
    const { rows } = await this.pool.query<ApacStorageCoverage>(
      'SELECT coverage_no AS "coverageNo", storage_ref AS "storageRef", treaty_ref AS "treatyRef", lien_flag AS "lienFlag" FROM qnm.apac_storage_coverage WHERE coverage_no = $1 ORDER BY storage_ref LIMIT 100',
      [coverageNo],
    );
    return rows;
  }

  async findByCoverageNo2(coverageNo: string): Promise<ApacStorageCoverage[]> {
    const { rows } = await this.pool.query<ApacStorageCoverage>(
      'SELECT coverage_no AS "coverageNo", storage_ref AS "storageRef", treaty_ref AS "treatyRef", lien_flag AS "lienFlag" FROM qnm.apac_storage_coverage WHERE coverage_no = $1 ORDER BY storage_ref LIMIT 500',
      [coverageNo],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ApacStorageCoverage[]> {
    const { rows } = await this.pool.query<ApacStorageCoverage>(
      'SELECT coverage_no AS "coverageNo", storage_ref AS "storageRef", treaty_ref AS "treatyRef", lien_flag AS "lienFlag" FROM qnm.apac_storage_coverage WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Apac storage coverage archives for the quarter-end accrual. */
export function isApacStorageCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage coverage flags for the claims handler queue. */
export function isApacStorageCoverageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage coverage archives for sanction screening. */
export function isApacStorageCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage coverage loads for the nightly close. */
export function isApacStorageCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage coverage posts after the broker amends the slip. */
export function isApacStorageCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage coverage validates for sanction screening. */
export function isApacStorageCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


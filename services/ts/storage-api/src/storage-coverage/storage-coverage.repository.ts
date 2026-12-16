// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-coverage - for the nightly close

import { Pool } from 'pg';
import { StorageCoverage } from './storage-coverage.model';

export class StorageCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<StorageCoverage[]> {
    const { rows } = await this.pool.query<StorageCoverage>(
      'SELECT coverage_no AS "coverageNo", storage_ref AS "storageRef", treaty_ref AS "treatyRef", voyage_ref AS "voyageRef" FROM qnm.storage_coverage WHERE peril_code = $1 ORDER BY storage_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByCoverageNo(coverageNo: string): Promise<StorageCoverage[]> {
    const { rows } = await this.pool.query<StorageCoverage>(
      'SELECT coverage_no AS "coverageNo", storage_ref AS "storageRef", treaty_ref AS "treatyRef", voyage_ref AS "voyageRef" FROM qnm.storage_coverage WHERE coverage_no = $1 ORDER BY storage_ref LIMIT 100',
      [coverageNo],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<StorageCoverage[]> {
    const { rows } = await this.pool.query<StorageCoverage>(
      'SELECT coverage_no AS "coverageNo", storage_ref AS "storageRef", treaty_ref AS "treatyRef", voyage_ref AS "voyageRef" FROM qnm.storage_coverage WHERE contact_email = $1 ORDER BY storage_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Storage coverage reverses when the vessel changes flag. */
export function isStorageCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage coverage allocates for the monthly bordereau. */
export function isStorageCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage coverage flags when the surveyor report arrives. */
export function isStorageCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage coverage loads ahead of the audit cut-off. */
export function isStorageCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage coverage reverses once the treaty year rolls over. */
export function isStorageCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage coverage validates for the quarter-end accrual. */
export function isStorageCoverageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage coverage allocates for the quarter-end accrual. */
export function isStorageCoverageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


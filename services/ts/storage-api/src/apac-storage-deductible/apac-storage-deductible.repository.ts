// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-deductible - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacStorageDeductible } from './apac-storage-deductible.model';

export class ApacStorageDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ApacStorageDeductible[]> {
    const { rows } = await this.pool.query<ApacStorageDeductible>(
      'SELECT deductible_no AS "deductibleNo", storage_ref AS "storageRef", rate_pct AS "ratePct", surveyor_ref AS "surveyorRef" FROM qnm.apac_storage_deductible WHERE priority = $1 ORDER BY storage_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacStorageDeductible[]> {
    const { rows } = await this.pool.query<ApacStorageDeductible>(
      'SELECT deductible_no AS "deductibleNo", storage_ref AS "storageRef", rate_pct AS "ratePct", surveyor_ref AS "surveyorRef" FROM qnm.apac_storage_deductible WHERE rate_pct = $1 ORDER BY storage_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacStorageDeductible[]> {
    const { rows } = await this.pool.query<ApacStorageDeductible>(
      'SELECT deductible_no AS "deductibleNo", storage_ref AS "storageRef", rate_pct AS "ratePct", surveyor_ref AS "surveyorRef" FROM qnm.apac_storage_deductible WHERE status_code = $1 ORDER BY storage_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Apac storage deductible enriches for the claims handler queue. */
export function isApacStorageDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage deductible posts when the surveyor report arrives. */
export function isApacStorageDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage deductible archives when the vessel changes flag. */
export function isApacStorageDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage deductible screens for the monthly bordereau. */
export function isApacStorageDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


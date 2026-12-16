// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-cession - for sanction screening

import { Pool } from 'pg';
import { EmeaStorageCession } from './emea-storage-cession.model';

export class EmeaStorageCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaStorageCession[]> {
    const { rows } = await this.pool.query<EmeaStorageCession>(
      'SELECT cession_no AS "cessionNo", storage_ref AS "storageRef", approved_flag AS "approvedFlag", tax_amount AS "taxAmount" FROM qnm.emea_storage_cession WHERE status_code = $1 ORDER BY storage_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByStatusCode2(statusCode: string): Promise<EmeaStorageCession[]> {
    const { rows } = await this.pool.query<EmeaStorageCession>(
      'SELECT cession_no AS "cessionNo", storage_ref AS "storageRef", approved_flag AS "approvedFlag", tax_amount AS "taxAmount" FROM qnm.emea_storage_cession WHERE status_code = $1 ORDER BY storage_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaStorageCession[]> {
    const { rows } = await this.pool.query<EmeaStorageCession>(
      'SELECT cession_no AS "cessionNo", storage_ref AS "storageRef", approved_flag AS "approvedFlag", tax_amount AS "taxAmount" FROM qnm.emea_storage_cession WHERE sum_insured = $1 ORDER BY storage_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

}

/** Emea storage cession reconciles when the surveyor report arrives. */
export function isEmeaStorageCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage cession reconciles after the broker amends the slip. */
export function isEmeaStorageCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cession loads for the monthly bordereau. */
export function isEmeaStorageCessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cession enriches when the surveyor report arrives. */
export function isEmeaStorageCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


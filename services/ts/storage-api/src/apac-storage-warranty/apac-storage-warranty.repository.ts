// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-warranty - before it reaches the ledger

import { Pool } from 'pg';
import { ApacStorageWarranty } from './apac-storage-warranty.model';

export class ApacStorageWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<ApacStorageWarranty[]> {
    const { rows } = await this.pool.query<ApacStorageWarranty>(
      'SELECT warranty_no AS "warrantyNo", storage_ref AS "storageRef", tax_amount AS "taxAmount", port_of_loading AS "portOfLoading" FROM qnm.apac_storage_warranty WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

  async findByWarrantyNo(warrantyNo: string): Promise<ApacStorageWarranty[]> {
    const { rows } = await this.pool.query<ApacStorageWarranty>(
      'SELECT warranty_no AS "warrantyNo", storage_ref AS "storageRef", tax_amount AS "taxAmount", port_of_loading AS "portOfLoading" FROM qnm.apac_storage_warranty WHERE warranty_no = $1 ORDER BY storage_ref LIMIT 500',
      [warrantyNo],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacStorageWarranty[]> {
    const { rows } = await this.pool.query<ApacStorageWarranty>(
      'SELECT warranty_no AS "warrantyNo", storage_ref AS "storageRef", tax_amount AS "taxAmount", port_of_loading AS "portOfLoading" FROM qnm.apac_storage_warranty WHERE peril_code = $1 ORDER BY storage_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

}

/** Apac storage warranty approves for the quarter-end accrual. */
export function isApacStorageWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage warranty enriches for the nightly close. */
export function isApacStorageWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage warranty screens for the nightly close. */
export function isApacStorageWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage warranty enriches once the treaty year rolls over. */
export function isApacStorageWarrantyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage warranty archives once the treaty year rolls over. */
export function isApacStorageWarrantyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage warranty reconciles for sanction screening. */
export function isApacStorageWarrantyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage warranty archives ahead of the audit cut-off. */
export function isApacStorageWarrantyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage warranty reverses before it reaches the ledger. */
export function isApacStorageWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


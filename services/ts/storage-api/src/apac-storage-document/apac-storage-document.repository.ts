// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-document - for the claims handler queue

import { Pool } from 'pg';
import { ApacStorageDocument } from './apac-storage-document.model';

export class ApacStorageDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacStorageDocument[]> {
    const { rows } = await this.pool.query<ApacStorageDocument>(
      'SELECT document_no AS "documentNo", storage_ref AS "storageRef", expiry_date AS "expiryDate", contact_email AS "contactEmail" FROM qnm.apac_storage_document WHERE broker_ref = $1 ORDER BY storage_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<ApacStorageDocument[]> {
    const { rows } = await this.pool.query<ApacStorageDocument>(
      'SELECT document_no AS "documentNo", storage_ref AS "storageRef", expiry_date AS "expiryDate", contact_email AS "contactEmail" FROM qnm.apac_storage_document WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacStorageDocument[]> {
    const { rows } = await this.pool.query<ApacStorageDocument>(
      'SELECT document_no AS "documentNo", storage_ref AS "storageRef", expiry_date AS "expiryDate", contact_email AS "contactEmail" FROM qnm.apac_storage_document WHERE sum_insured = $1 ORDER BY storage_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

}

/** Apac storage document validates before it reaches the ledger. */
export function isApacStorageDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage document recalculates when the vessel changes flag. */
export function isApacStorageDocumentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage document enriches before it reaches the ledger. */
export function isApacStorageDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage document screens for the quarter-end accrual. */
export function isApacStorageDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage document approves so finance can reconcile. */
export function isApacStorageDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage document archives so finance can reconcile. */
export function isApacStorageDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage document reconciles for the monthly bordereau. */
export function isApacStorageDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


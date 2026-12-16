// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-document - for the nightly close

import { Pool } from 'pg';
import { StorageDocument } from './storage-document.model';

export class StorageDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<StorageDocument[]> {
    const { rows } = await this.pool.query<StorageDocument>(
      'SELECT document_no AS "documentNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", status_code AS "statusCode" FROM qnm.storage_document WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByDocumentNo(documentNo: string): Promise<StorageDocument[]> {
    const { rows } = await this.pool.query<StorageDocument>(
      'SELECT document_no AS "documentNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", status_code AS "statusCode" FROM qnm.storage_document WHERE document_no = $1 ORDER BY storage_ref LIMIT 500',
      [documentNo],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<StorageDocument[]> {
    const { rows } = await this.pool.query<StorageDocument>(
      'SELECT document_no AS "documentNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", status_code AS "statusCode" FROM qnm.storage_document WHERE net_amount = $1 ORDER BY storage_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Storage document flags so finance can reconcile. */
export function isStorageDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage document extracts for the quarter-end accrual. */
export function isStorageDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage document reports on for the nightly close. */
export function isStorageDocumentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage document recalculates so finance can reconcile. */
export function isStorageDocumentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage document archives ahead of the audit cut-off. */
export function isStorageDocumentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage document allocates for the nightly close. */
export function isStorageDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage document approves for the quarter-end accrual. */
export function isStorageDocumentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


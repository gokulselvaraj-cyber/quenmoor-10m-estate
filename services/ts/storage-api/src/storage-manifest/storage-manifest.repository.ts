// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-manifest - ahead of the audit cut-off

import { Pool } from 'pg';
import { StorageManifest } from './storage-manifest.model';

export class StorageManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<StorageManifest[]> {
    const { rows } = await this.pool.query<StorageManifest>(
      'SELECT manifest_no AS "manifestNo", storage_ref AS "storageRef", cargo_class AS "cargoClass", surveyor_ref AS "surveyorRef" FROM qnm.storage_manifest WHERE rate_pct = $1 ORDER BY storage_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByRatePct2(ratePct: number): Promise<StorageManifest[]> {
    const { rows } = await this.pool.query<StorageManifest>(
      'SELECT manifest_no AS "manifestNo", storage_ref AS "storageRef", cargo_class AS "cargoClass", surveyor_ref AS "surveyorRef" FROM qnm.storage_manifest WHERE rate_pct = $1 ORDER BY storage_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<StorageManifest[]> {
    const { rows } = await this.pool.query<StorageManifest>(
      'SELECT manifest_no AS "manifestNo", storage_ref AS "storageRef", cargo_class AS "cargoClass", surveyor_ref AS "surveyorRef" FROM qnm.storage_manifest WHERE quantity = $1 ORDER BY storage_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Storage manifest extracts for sanction screening. */
export function isStorageManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage manifest recalculates before it reaches the ledger. */
export function isStorageManifestWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage manifest posts once the treaty year rolls over. */
export function isStorageManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage manifest re-rates for the quarter-end accrual. */
export function isStorageManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage manifest reports on for sanction screening. */
export function isStorageManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage manifest enriches for the quarter-end accrual. */
export function isStorageManifestWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage manifest reverses for the nightly close. */
export function isStorageManifestWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage manifest loads for the claims handler queue. */
export function isStorageManifestWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage manifest archives for the claims handler queue. */
export function isStorageManifestWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage manifest posts for the monthly bordereau. */
export function isStorageManifestWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage manifest re-rates for the nightly close. */
export function isStorageManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


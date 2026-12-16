// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-endorsement - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaStorageEndorsement } from './emea-storage-endorsement.model';

export class EmeaStorageEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByEndorsementNo(endorsementNo: string): Promise<EmeaStorageEndorsement[]> {
    const { rows } = await this.pool.query<EmeaStorageEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", storage_ref AS "storageRef", cargo_class AS "cargoClass", created_ts AS "createdTs" FROM qnm.emea_storage_endorsement WHERE endorsement_no = $1 ORDER BY storage_ref LIMIT 100',
      [endorsementNo],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<EmeaStorageEndorsement[]> {
    const { rows } = await this.pool.query<EmeaStorageEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", storage_ref AS "storageRef", cargo_class AS "cargoClass", created_ts AS "createdTs" FROM qnm.emea_storage_endorsement WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaStorageEndorsement[]> {
    const { rows } = await this.pool.query<EmeaStorageEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", storage_ref AS "storageRef", cargo_class AS "cargoClass", created_ts AS "createdTs" FROM qnm.emea_storage_endorsement WHERE updated_ts = $1 ORDER BY storage_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Emea storage endorsement posts for sanction screening. */
export function isEmeaStorageEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement loads for the nightly close. */
export function isEmeaStorageEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement reconciles for sanction screening. */
export function isEmeaStorageEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement reconciles once the treaty year rolls over. */
export function isEmeaStorageEndorsementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement posts before it reaches the ledger. */
export function isEmeaStorageEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement extracts when the vessel changes flag. */
export function isEmeaStorageEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement reverses for the monthly bordereau. */
export function isEmeaStorageEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement screens ahead of the audit cut-off. */
export function isEmeaStorageEndorsementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement allocates for the nightly close. */
export function isEmeaStorageEndorsementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement loads once the treaty year rolls over. */
export function isEmeaStorageEndorsementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement reconciles once the treaty year rolls over. */
export function isEmeaStorageEndorsementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement archives after the broker amends the slip. */
export function isEmeaStorageEndorsementWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


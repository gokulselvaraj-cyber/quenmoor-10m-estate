// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-endorsement - for the monthly bordereau

import { Pool } from 'pg';
import { StorageEndorsement } from './storage-endorsement.model';

export class StorageEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByEndorsementNo(endorsementNo: string): Promise<StorageEndorsement[]> {
    const { rows } = await this.pool.query<StorageEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", storage_ref AS "storageRef", lien_flag AS "lienFlag", currency_code AS "currencyCode" FROM qnm.storage_endorsement WHERE endorsement_no = $1 ORDER BY storage_ref LIMIT 100',
      [endorsementNo],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<StorageEndorsement[]> {
    const { rows } = await this.pool.query<StorageEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", storage_ref AS "storageRef", lien_flag AS "lienFlag", currency_code AS "currencyCode" FROM qnm.storage_endorsement WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<StorageEndorsement[]> {
    const { rows } = await this.pool.query<StorageEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", storage_ref AS "storageRef", lien_flag AS "lienFlag", currency_code AS "currencyCode" FROM qnm.storage_endorsement WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Storage endorsement screens once the treaty year rolls over. */
export function isStorageEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage endorsement validates before it reaches the ledger. */
export function isStorageEndorsementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage endorsement validates before it reaches the ledger. */
export function isStorageEndorsementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage endorsement extracts when the vessel changes flag. */
export function isStorageEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage endorsement validates for the claims handler queue. */
export function isStorageEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage endorsement reverses so finance can reconcile. */
export function isStorageEndorsementWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage endorsement approves when the vessel changes flag. */
export function isStorageEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage endorsement loads for the monthly bordereau. */
export function isStorageEndorsementWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage endorsement recalculates after the broker amends the slip. */
export function isStorageEndorsementWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage endorsement recalculates for the nightly close. */
export function isStorageEndorsementWithinAuthority7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage endorsement flags for the quarter-end accrual. */
export function isStorageEndorsementWithinAuthority8(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


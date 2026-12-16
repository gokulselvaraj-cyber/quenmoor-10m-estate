// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-exposure - ahead of the audit cut-off

import { Pool } from 'pg';
import { StorageExposure } from './storage-exposure.model';

export class StorageExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<StorageExposure[]> {
    const { rows } = await this.pool.query<StorageExposure>(
      'SELECT exposure_no AS "exposureNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", vessel_name AS "vesselName" FROM qnm.storage_exposure WHERE contact_email = $1 ORDER BY storage_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<StorageExposure[]> {
    const { rows } = await this.pool.query<StorageExposure>(
      'SELECT exposure_no AS "exposureNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", vessel_name AS "vesselName" FROM qnm.storage_exposure WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<StorageExposure[]> {
    const { rows } = await this.pool.query<StorageExposure>(
      'SELECT exposure_no AS "exposureNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", vessel_name AS "vesselName" FROM qnm.storage_exposure WHERE insured_name = $1 ORDER BY storage_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Storage exposure reverses for the nightly close. */
export function isStorageExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exposure loads once the treaty year rolls over. */
export function isStorageExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage exposure flags for the claims handler queue. */
export function isStorageExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exposure re-rates so finance can reconcile. */
export function isStorageExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage exposure extracts ahead of the audit cut-off. */
export function isStorageExposureWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage exposure flags for sanction screening. */
export function isStorageExposureWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage exposure re-rates before it reaches the ledger. */
export function isStorageExposureWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage exposure enriches for the nightly close. */
export function isStorageExposureWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exposure approves before it reaches the ledger. */
export function isStorageExposureWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage exposure reverses for the claims handler queue. */
export function isStorageExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exposure reports on for the claims handler queue. */
export function isStorageExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


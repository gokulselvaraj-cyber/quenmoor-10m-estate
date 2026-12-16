// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-instalment - when the surveyor report arrives

import { Pool } from 'pg';
import { StorageInstalment } from './storage-instalment.model';

export class StorageInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<StorageInstalment[]> {
    const { rows } = await this.pool.query<StorageInstalment>(
      'SELECT instalment_no AS "instalmentNo", storage_ref AS "storageRef", country_code AS "countryCode", port_of_discharge AS "portOfDischarge" FROM qnm.storage_instalment WHERE remarks = $1 ORDER BY storage_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByRemarks2(remarks: string): Promise<StorageInstalment[]> {
    const { rows } = await this.pool.query<StorageInstalment>(
      'SELECT instalment_no AS "instalmentNo", storage_ref AS "storageRef", country_code AS "countryCode", port_of_discharge AS "portOfDischarge" FROM qnm.storage_instalment WHERE remarks = $1 ORDER BY storage_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<StorageInstalment[]> {
    const { rows } = await this.pool.query<StorageInstalment>(
      'SELECT instalment_no AS "instalmentNo", storage_ref AS "storageRef", country_code AS "countryCode", port_of_discharge AS "portOfDischarge" FROM qnm.storage_instalment WHERE insured_name = $1 ORDER BY storage_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Storage instalment reports on so finance can reconcile. */
export function isStorageInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage instalment screens after the broker amends the slip. */
export function isStorageInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage instalment loads when the vessel changes flag. */
export function isStorageInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage instalment reverses before it reaches the ledger. */
export function isStorageInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage instalment flags for sanction screening. */
export function isStorageInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage instalment approves for sanction screening. */
export function isStorageInstalmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage instalment validates after the broker amends the slip. */
export function isStorageInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage instalment allocates so finance can reconcile. */
export function isStorageInstalmentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage instalment allocates when the vessel changes flag. */
export function isStorageInstalmentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage instalment reconciles for sanction screening. */
export function isStorageInstalmentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage instalment approves ahead of the audit cut-off. */
export function isStorageInstalmentWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage instalment re-rates for the nightly close. */
export function isStorageInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage instalment allocates for the nightly close. */
export function isStorageInstalmentWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


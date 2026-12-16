// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-salvage - once the treaty year rolls over

import { Pool } from 'pg';
import { StorageSalvage } from './storage-salvage.model';

export class StorageSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<StorageSalvage[]> {
    const { rows } = await this.pool.query<StorageSalvage>(
      'SELECT salvage_no AS "salvageNo", storage_ref AS "storageRef", cargo_class AS "cargoClass", deductible_amount AS "deductibleAmount" FROM qnm.storage_salvage WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<StorageSalvage[]> {
    const { rows } = await this.pool.query<StorageSalvage>(
      'SELECT salvage_no AS "salvageNo", storage_ref AS "storageRef", cargo_class AS "cargoClass", deductible_amount AS "deductibleAmount" FROM qnm.storage_salvage WHERE updated_ts = $1 ORDER BY storage_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<StorageSalvage[]> {
    const { rows } = await this.pool.query<StorageSalvage>(
      'SELECT salvage_no AS "salvageNo", storage_ref AS "storageRef", cargo_class AS "cargoClass", deductible_amount AS "deductibleAmount" FROM qnm.storage_salvage WHERE cargo_class = $1 ORDER BY storage_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Storage salvage flags once the treaty year rolls over. */
export function isStorageSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage salvage approves once the treaty year rolls over. */
export function isStorageSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage salvage allocates before it reaches the ledger. */
export function isStorageSalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage salvage archives when the surveyor report arrives. */
export function isStorageSalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage salvage loads for the claims handler queue. */
export function isStorageSalvageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage salvage reports on when the surveyor report arrives. */
export function isStorageSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage salvage approves so finance can reconcile. */
export function isStorageSalvageWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage salvage archives for the nightly close. */
export function isStorageSalvageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage salvage reports on once the treaty year rolls over. */
export function isStorageSalvageWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage salvage allocates for the nightly close. */
export function isStorageSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage salvage recalculates for the nightly close. */
export function isStorageSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage salvage validates ahead of the audit cut-off. */
export function isStorageSalvageWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage salvage enriches for the nightly close. */
export function isStorageSalvageWithinAuthority7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-tariff - for the monthly bordereau

import { Pool } from 'pg';
import { StorageTariff } from './storage-tariff.model';

export class StorageTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<StorageTariff[]> {
    const { rows } = await this.pool.query<StorageTariff>(
      'SELECT tariff_no AS "tariffNo", storage_ref AS "storageRef", voyage_ref AS "voyageRef", remarks AS "remarks" FROM qnm.storage_tariff WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<StorageTariff[]> {
    const { rows } = await this.pool.query<StorageTariff>(
      'SELECT tariff_no AS "tariffNo", storage_ref AS "storageRef", voyage_ref AS "voyageRef", remarks AS "remarks" FROM qnm.storage_tariff WHERE lien_flag = $1 ORDER BY storage_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<StorageTariff[]> {
    const { rows } = await this.pool.query<StorageTariff>(
      'SELECT tariff_no AS "tariffNo", storage_ref AS "storageRef", voyage_ref AS "voyageRef", remarks AS "remarks" FROM qnm.storage_tariff WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Storage tariff screens for the monthly bordereau. */
export function isStorageTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage tariff loads for sanction screening. */
export function isStorageTariffWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage tariff posts when the vessel changes flag. */
export function isStorageTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage tariff allocates for the quarter-end accrual. */
export function isStorageTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage tariff extracts ahead of the audit cut-off. */
export function isStorageTariffWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage tariff enriches for the monthly bordereau. */
export function isStorageTariffWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage tariff posts when the surveyor report arrives. */
export function isStorageTariffWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage tariff reports on when the surveyor report arrives. */
export function isStorageTariffWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage tariff validates when the surveyor report arrives. */
export function isStorageTariffWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage tariff posts once the treaty year rolls over. */
export function isStorageTariffWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage tariff approves for the quarter-end accrual. */
export function isStorageTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage tariff approves so finance can reconcile. */
export function isStorageTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage tariff extracts for the claims handler queue. */
export function isStorageTariffWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


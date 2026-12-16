// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-depot - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacStorageDepot } from './apac-storage-depot.model';

export class ApacStorageDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ApacStorageDepot[]> {
    const { rows } = await this.pool.query<ApacStorageDepot>(
      'SELECT depot_no AS "depotNo", storage_ref AS "storageRef", cargo_class AS "cargoClass", tax_amount AS "taxAmount" FROM qnm.apac_storage_depot WHERE remarks = $1 ORDER BY storage_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacStorageDepot[]> {
    const { rows } = await this.pool.query<ApacStorageDepot>(
      'SELECT depot_no AS "depotNo", storage_ref AS "storageRef", cargo_class AS "cargoClass", tax_amount AS "taxAmount" FROM qnm.apac_storage_depot WHERE cargo_class = $1 ORDER BY storage_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacStorageDepot[]> {
    const { rows } = await this.pool.query<ApacStorageDepot>(
      'SELECT depot_no AS "depotNo", storage_ref AS "storageRef", cargo_class AS "cargoClass", tax_amount AS "taxAmount" FROM qnm.apac_storage_depot WHERE priority = $1 ORDER BY storage_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Apac storage depot reconciles before it reaches the ledger. */
export function isApacStorageDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage depot reconciles when the surveyor report arrives. */
export function isApacStorageDepotWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage depot enriches for the nightly close. */
export function isApacStorageDepotWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage depot recalculates when the vessel changes flag. */
export function isApacStorageDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage depot reconciles so finance can reconcile. */
export function isApacStorageDepotWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage depot flags after the broker amends the slip. */
export function isApacStorageDepotWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage depot validates when the vessel changes flag. */
export function isApacStorageDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage depot re-rates before it reaches the ledger. */
export function isApacStorageDepotWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage depot screens for the nightly close. */
export function isApacStorageDepotWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage depot approves when the surveyor report arrives. */
export function isApacStorageDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


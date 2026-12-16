// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-depot - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaStorageDepot } from './emea-storage-depot.model';

export class EmeaStorageDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<EmeaStorageDepot[]> {
    const { rows } = await this.pool.query<EmeaStorageDepot>(
      'SELECT depot_no AS "depotNo", storage_ref AS "storageRef", surveyor_ref AS "surveyorRef", cargo_class AS "cargoClass" FROM qnm.emea_storage_depot WHERE created_by = $1 ORDER BY storage_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaStorageDepot[]> {
    const { rows } = await this.pool.query<EmeaStorageDepot>(
      'SELECT depot_no AS "depotNo", storage_ref AS "storageRef", surveyor_ref AS "surveyorRef", cargo_class AS "cargoClass" FROM qnm.emea_storage_depot WHERE cargo_class = $1 ORDER BY storage_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByCargoClass2(cargoClass: string): Promise<EmeaStorageDepot[]> {
    const { rows } = await this.pool.query<EmeaStorageDepot>(
      'SELECT depot_no AS "depotNo", storage_ref AS "storageRef", surveyor_ref AS "surveyorRef", cargo_class AS "cargoClass" FROM qnm.emea_storage_depot WHERE cargo_class = $1 ORDER BY storage_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Emea storage depot recalculates ahead of the audit cut-off. */
export function isEmeaStorageDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage depot flags when the surveyor report arrives. */
export function isEmeaStorageDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage depot reverses ahead of the audit cut-off. */
export function isEmeaStorageDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage depot reconciles after the broker amends the slip. */
export function isEmeaStorageDepotWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage depot recalculates after the broker amends the slip. */
export function isEmeaStorageDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage depot reconciles ahead of the audit cut-off. */
export function isEmeaStorageDepotWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage depot validates for the nightly close. */
export function isEmeaStorageDepotWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage depot validates when the vessel changes flag. */
export function isEmeaStorageDepotWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage depot re-rates so finance can reconcile. */
export function isEmeaStorageDepotWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage depot approves once the treaty year rolls over. */
export function isEmeaStorageDepotWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage depot validates once the treaty year rolls over. */
export function isEmeaStorageDepotWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


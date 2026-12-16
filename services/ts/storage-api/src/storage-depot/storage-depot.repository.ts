// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-depot - for the monthly bordereau

import { Pool } from 'pg';
import { StorageDepot } from './storage-depot.model';

export class StorageDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<StorageDepot[]> {
    const { rows } = await this.pool.query<StorageDepot>(
      'SELECT depot_no AS "depotNo", storage_ref AS "storageRef", surveyor_ref AS "surveyorRef", approved_flag AS "approvedFlag" FROM qnm.storage_depot WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByVesselName2(vesselName: string): Promise<StorageDepot[]> {
    const { rows } = await this.pool.query<StorageDepot>(
      'SELECT depot_no AS "depotNo", storage_ref AS "storageRef", surveyor_ref AS "surveyorRef", approved_flag AS "approvedFlag" FROM qnm.storage_depot WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<StorageDepot[]> {
    const { rows } = await this.pool.query<StorageDepot>(
      'SELECT depot_no AS "depotNo", storage_ref AS "storageRef", surveyor_ref AS "surveyorRef", approved_flag AS "approvedFlag" FROM qnm.storage_depot WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Storage depot reverses ahead of the audit cut-off. */
export function isStorageDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage depot allocates after the broker amends the slip. */
export function isStorageDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage depot archives when the vessel changes flag. */
export function isStorageDepotWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage depot flags for sanction screening. */
export function isStorageDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage depot reports on ahead of the audit cut-off. */
export function isStorageDepotWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage depot archives when the vessel changes flag. */
export function isStorageDepotWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


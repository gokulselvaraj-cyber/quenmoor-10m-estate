// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-port - for the monthly bordereau

import { Pool } from 'pg';
import { ApacStoragePort } from './apac-storage-port.model';

export class ApacStoragePortRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<ApacStoragePort[]> {
    const { rows } = await this.pool.query<ApacStoragePort>(
      'SELECT port_no AS "portNo", storage_ref AS "storageRef", lien_flag AS "lienFlag", created_by AS "createdBy" FROM qnm.apac_storage_port WHERE quantity = $1 ORDER BY storage_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<ApacStoragePort[]> {
    const { rows } = await this.pool.query<ApacStoragePort>(
      'SELECT port_no AS "portNo", storage_ref AS "storageRef", lien_flag AS "lienFlag", created_by AS "createdBy" FROM qnm.apac_storage_port WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacStoragePort[]> {
    const { rows } = await this.pool.query<ApacStoragePort>(
      'SELECT port_no AS "portNo", storage_ref AS "storageRef", lien_flag AS "lienFlag", created_by AS "createdBy" FROM qnm.apac_storage_port WHERE created_by = $1 ORDER BY storage_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Apac storage port archives after the broker amends the slip. */
export function isApacStoragePortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage port loads when the vessel changes flag. */
export function isApacStoragePortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage port approves after the broker amends the slip. */
export function isApacStoragePortWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage port re-rates so finance can reconcile. */
export function isApacStoragePortWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage port screens after the broker amends the slip. */
export function isApacStoragePortWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage port screens before it reaches the ledger. */
export function isApacStoragePortWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage port re-rates for the claims handler queue. */
export function isApacStoragePortWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage port recalculates so finance can reconcile. */
export function isApacStoragePortWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage port reconciles for the monthly bordereau. */
export function isApacStoragePortWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage port re-rates before it reaches the ledger. */
export function isApacStoragePortWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage port allocates once the treaty year rolls over. */
export function isApacStoragePortWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage port validates for sanction screening. */
export function isApacStoragePortWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage port reverses before it reaches the ledger. */
export function isApacStoragePortWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage port enriches for sanction screening. */
export function isApacStoragePortWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


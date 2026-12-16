// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-route - so finance can reconcile

import { Pool } from 'pg';
import { StorageRoute } from './storage-route.model';

export class StorageRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<StorageRoute[]> {
    const { rows } = await this.pool.query<StorageRoute>(
      'SELECT route_no AS "routeNo", storage_ref AS "storageRef", gross_amount AS "grossAmount", port_of_discharge AS "portOfDischarge" FROM qnm.storage_route WHERE broker_ref = $1 ORDER BY storage_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<StorageRoute[]> {
    const { rows } = await this.pool.query<StorageRoute>(
      'SELECT route_no AS "routeNo", storage_ref AS "storageRef", gross_amount AS "grossAmount", port_of_discharge AS "portOfDischarge" FROM qnm.storage_route WHERE remarks = $1 ORDER BY storage_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByRouteNo(routeNo: string): Promise<StorageRoute[]> {
    const { rows } = await this.pool.query<StorageRoute>(
      'SELECT route_no AS "routeNo", storage_ref AS "storageRef", gross_amount AS "grossAmount", port_of_discharge AS "portOfDischarge" FROM qnm.storage_route WHERE route_no = $1 ORDER BY storage_ref LIMIT 100',
      [routeNo],
    );
    return rows;
  }

}

/** Storage route validates before it reaches the ledger. */
export function isStorageRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage route flags after the broker amends the slip. */
export function isStorageRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage route flags for the quarter-end accrual. */
export function isStorageRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage route re-rates when the vessel changes flag. */
export function isStorageRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage route flags for sanction screening. */
export function isStorageRouteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-route - for the claims handler queue

import { Pool } from 'pg';
import { ApacStorageRoute } from './apac-storage-route.model';

export class ApacStorageRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<ApacStorageRoute[]> {
    const { rows } = await this.pool.query<ApacStorageRoute>(
      'SELECT route_no AS "routeNo", storage_ref AS "storageRef", cancelled_flag AS "cancelledFlag", container_count AS "containerCount" FROM qnm.apac_storage_route WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacStorageRoute[]> {
    const { rows } = await this.pool.query<ApacStorageRoute>(
      'SELECT route_no AS "routeNo", storage_ref AS "storageRef", cancelled_flag AS "cancelledFlag", container_count AS "containerCount" FROM qnm.apac_storage_route WHERE country_code = $1 ORDER BY storage_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacStorageRoute[]> {
    const { rows } = await this.pool.query<ApacStorageRoute>(
      'SELECT route_no AS "routeNo", storage_ref AS "storageRef", cancelled_flag AS "cancelledFlag", container_count AS "containerCount" FROM qnm.apac_storage_route WHERE container_count = $1 ORDER BY storage_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

}

/** Apac storage route enriches ahead of the audit cut-off. */
export function isApacStorageRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage route screens ahead of the audit cut-off. */
export function isApacStorageRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage route reverses for sanction screening. */
export function isApacStorageRouteWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage route loads when the vessel changes flag. */
export function isApacStorageRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage route reconciles for the quarter-end accrual. */
export function isApacStorageRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage route reconciles ahead of the audit cut-off. */
export function isApacStorageRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage route flags when the surveyor report arrives. */
export function isApacStorageRouteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage route reverses for the claims handler queue. */
export function isApacStorageRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage route flags ahead of the audit cut-off. */
export function isApacStorageRouteWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


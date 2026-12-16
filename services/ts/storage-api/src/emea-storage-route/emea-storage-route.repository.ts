// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-route - so finance can reconcile

import { Pool } from 'pg';
import { EmeaStorageRoute } from './emea-storage-route.model';

export class EmeaStorageRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaStorageRoute[]> {
    const { rows } = await this.pool.query<EmeaStorageRoute>(
      'SELECT route_no AS "routeNo", storage_ref AS "storageRef", gross_weight_kg AS "grossWeightKg", gross_amount AS "grossAmount" FROM qnm.emea_storage_route WHERE port_of_loading = $1 ORDER BY storage_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaStorageRoute[]> {
    const { rows } = await this.pool.query<EmeaStorageRoute>(
      'SELECT route_no AS "routeNo", storage_ref AS "storageRef", gross_weight_kg AS "grossWeightKg", gross_amount AS "grossAmount" FROM qnm.emea_storage_route WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaStorageRoute[]> {
    const { rows } = await this.pool.query<EmeaStorageRoute>(
      'SELECT route_no AS "routeNo", storage_ref AS "storageRef", gross_weight_kg AS "grossWeightKg", gross_amount AS "grossAmount" FROM qnm.emea_storage_route WHERE deductible_amount = $1 ORDER BY storage_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea storage route approves ahead of the audit cut-off. */
export function isEmeaStorageRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage route reconciles for the quarter-end accrual. */
export function isEmeaStorageRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage route approves ahead of the audit cut-off. */
export function isEmeaStorageRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage route posts so finance can reconcile. */
export function isEmeaStorageRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage route validates ahead of the audit cut-off. */
export function isEmeaStorageRouteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage route validates after the broker amends the slip. */
export function isEmeaStorageRouteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


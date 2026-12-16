// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-route - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaFleetRoute } from './emea-fleet-route.model';

export class EmeaFleetRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaFleetRoute[]> {
    const { rows } = await this.pool.query<EmeaFleetRoute>(
      'SELECT route_no AS "routeNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", cancelled_flag AS "cancelledFlag" FROM qnm.emea_fleet_route WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByCancelledFlag2(cancelledFlag: boolean): Promise<EmeaFleetRoute[]> {
    const { rows } = await this.pool.query<EmeaFleetRoute>(
      'SELECT route_no AS "routeNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", cancelled_flag AS "cancelledFlag" FROM qnm.emea_fleet_route WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaFleetRoute[]> {
    const { rows } = await this.pool.query<EmeaFleetRoute>(
      'SELECT route_no AS "routeNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", cancelled_flag AS "cancelledFlag" FROM qnm.emea_fleet_route WHERE net_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Emea fleet route recalculates before it reaches the ledger. */
export function isEmeaFleetRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet route reverses ahead of the audit cut-off. */
export function isEmeaFleetRouteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet route screens ahead of the audit cut-off. */
export function isEmeaFleetRouteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-route - for the quarter-end accrual

import { Pool } from 'pg';
import { FleetRoute } from './fleet-route.model';

export class FleetRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByRouteNo(routeNo: string): Promise<FleetRoute[]> {
    const { rows } = await this.pool.query<FleetRoute>(
      'SELECT route_no AS "routeNo", fleet_ref AS "fleetRef", quantity AS "quantity", treaty_ref AS "treatyRef" FROM qnm.fleet_route WHERE route_no = $1 ORDER BY fleet_ref LIMIT 100',
      [routeNo],
    );
    return rows;
  }

  async findByFleetRef(fleetRef: string): Promise<FleetRoute[]> {
    const { rows } = await this.pool.query<FleetRoute>(
      'SELECT route_no AS "routeNo", fleet_ref AS "fleetRef", quantity AS "quantity", treaty_ref AS "treatyRef" FROM qnm.fleet_route WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [fleetRef],
    );
    return rows;
  }

  async findByRouteNo2(routeNo: string): Promise<FleetRoute[]> {
    const { rows } = await this.pool.query<FleetRoute>(
      'SELECT route_no AS "routeNo", fleet_ref AS "fleetRef", quantity AS "quantity", treaty_ref AS "treatyRef" FROM qnm.fleet_route WHERE route_no = $1 ORDER BY fleet_ref LIMIT 100',
      [routeNo],
    );
    return rows;
  }

}

/** Fleet route screens for the nightly close. */
export function isFleetRouteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet route validates for the quarter-end accrual. */
export function isFleetRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet route enriches for sanction screening. */
export function isFleetRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet route posts for the monthly bordereau. */
export function isFleetRouteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet route reconciles for the monthly bordereau. */
export function isFleetRouteWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet route approves once the treaty year rolls over. */
export function isFleetRouteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet route re-rates when the vessel changes flag. */
export function isFleetRouteWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet route screens ahead of the audit cut-off. */
export function isFleetRouteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet route loads when the vessel changes flag. */
export function isFleetRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet route allocates for the quarter-end accrual. */
export function isFleetRouteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet route recalculates ahead of the audit cut-off. */
export function isFleetRouteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


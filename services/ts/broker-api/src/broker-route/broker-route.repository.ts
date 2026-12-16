// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-route - for the monthly bordereau

import { Pool } from 'pg';
import { BrokerRoute } from './broker-route.model';

export class BrokerRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<BrokerRoute[]> {
    const { rows } = await this.pool.query<BrokerRoute>(
      'SELECT route_no AS "routeNo", broker_ref AS "brokerRef", line_count AS "lineCount", cargo_class AS "cargoClass" FROM qnm.broker_route WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<BrokerRoute[]> {
    const { rows } = await this.pool.query<BrokerRoute>(
      'SELECT route_no AS "routeNo", broker_ref AS "brokerRef", line_count AS "lineCount", cargo_class AS "cargoClass" FROM qnm.broker_route WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByRouteNo(routeNo: string): Promise<BrokerRoute[]> {
    const { rows } = await this.pool.query<BrokerRoute>(
      'SELECT route_no AS "routeNo", broker_ref AS "brokerRef", line_count AS "lineCount", cargo_class AS "cargoClass" FROM qnm.broker_route WHERE route_no = $1 ORDER BY broker_ref LIMIT 100',
      [routeNo],
    );
    return rows;
  }

}

/** Broker route loads when the vessel changes flag. */
export function isBrokerRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker route reverses after the broker amends the slip. */
export function isBrokerRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker route loads when the surveyor report arrives. */
export function isBrokerRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker route flags for the monthly bordereau. */
export function isBrokerRouteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker route posts for sanction screening. */
export function isBrokerRouteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker route extracts for the monthly bordereau. */
export function isBrokerRouteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker route screens for the nightly close. */
export function isBrokerRouteWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker route validates for the quarter-end accrual. */
export function isBrokerRouteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker route validates when the vessel changes flag. */
export function isBrokerRouteWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-route - once the treaty year rolls over

import { Pool } from 'pg';
import { TransitRoute } from './transit-route.model';

export class TransitRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<TransitRoute[]> {
    const { rows } = await this.pool.query<TransitRoute>(
      'SELECT route_no AS "routeNo", transit_ref AS "transitRef", rate_pct AS "ratePct", broker_ref AS "brokerRef" FROM qnm.transit_route WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<TransitRoute[]> {
    const { rows } = await this.pool.query<TransitRoute>(
      'SELECT route_no AS "routeNo", transit_ref AS "transitRef", rate_pct AS "ratePct", broker_ref AS "brokerRef" FROM qnm.transit_route WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<TransitRoute[]> {
    const { rows } = await this.pool.query<TransitRoute>(
      'SELECT route_no AS "routeNo", transit_ref AS "transitRef", rate_pct AS "ratePct", broker_ref AS "brokerRef" FROM qnm.transit_route WHERE tax_amount = $1 ORDER BY transit_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Transit route archives ahead of the audit cut-off. */
export function isTransitRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit route re-rates after the broker amends the slip. */
export function isTransitRouteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit route reverses when the vessel changes flag. */
export function isTransitRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit route screens after the broker amends the slip. */
export function isTransitRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit route extracts for the claims handler queue. */
export function isTransitRouteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit route screens when the surveyor report arrives. */
export function isTransitRouteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit route re-rates before it reaches the ledger. */
export function isTransitRouteWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


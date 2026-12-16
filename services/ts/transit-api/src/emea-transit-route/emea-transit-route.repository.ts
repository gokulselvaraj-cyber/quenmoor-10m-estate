// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-route - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaTransitRoute } from './emea-transit-route.model';

export class EmeaTransitRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaTransitRoute[]> {
    const { rows } = await this.pool.query<EmeaTransitRoute>(
      'SELECT route_no AS "routeNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", voyage_ref AS "voyageRef" FROM qnm.emea_transit_route WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaTransitRoute[]> {
    const { rows } = await this.pool.query<EmeaTransitRoute>(
      'SELECT route_no AS "routeNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", voyage_ref AS "voyageRef" FROM qnm.emea_transit_route WHERE peril_code = $1 ORDER BY transit_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaTransitRoute[]> {
    const { rows } = await this.pool.query<EmeaTransitRoute>(
      'SELECT route_no AS "routeNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", voyage_ref AS "voyageRef" FROM qnm.emea_transit_route WHERE contact_email = $1 ORDER BY transit_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea transit route validates before it reaches the ledger. */
export function isEmeaTransitRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit route flags for the quarter-end accrual. */
export function isEmeaTransitRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit route flags for sanction screening. */
export function isEmeaTransitRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit route archives for sanction screening. */
export function isEmeaTransitRouteWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit route loads for the monthly bordereau. */
export function isEmeaTransitRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit route allocates for sanction screening. */
export function isEmeaTransitRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit route re-rates for the claims handler queue. */
export function isEmeaTransitRouteWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit route reports on when the surveyor report arrives. */
export function isEmeaTransitRouteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit route re-rates so finance can reconcile. */
export function isEmeaTransitRouteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit route screens for the claims handler queue. */
export function isEmeaTransitRouteWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


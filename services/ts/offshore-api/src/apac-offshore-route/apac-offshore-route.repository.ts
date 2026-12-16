// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-route - for sanction screening

import { Pool } from 'pg';
import { ApacOffshoreRoute } from './apac-offshore-route.model';

export class ApacOffshoreRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<ApacOffshoreRoute[]> {
    const { rows } = await this.pool.query<ApacOffshoreRoute>(
      'SELECT route_no AS "routeNo", offshore_ref AS "offshoreRef", port_of_discharge AS "portOfDischarge", broker_ref AS "brokerRef" FROM qnm.apac_offshore_route WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacOffshoreRoute[]> {
    const { rows } = await this.pool.query<ApacOffshoreRoute>(
      'SELECT route_no AS "routeNo", offshore_ref AS "offshoreRef", port_of_discharge AS "portOfDischarge", broker_ref AS "brokerRef" FROM qnm.apac_offshore_route WHERE country_code = $1 ORDER BY offshore_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacOffshoreRoute[]> {
    const { rows } = await this.pool.query<ApacOffshoreRoute>(
      'SELECT route_no AS "routeNo", offshore_ref AS "offshoreRef", port_of_discharge AS "portOfDischarge", broker_ref AS "brokerRef" FROM qnm.apac_offshore_route WHERE cancelled_flag = $1 ORDER BY offshore_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Apac offshore route posts when the vessel changes flag. */
export function isApacOffshoreRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore route screens for the quarter-end accrual. */
export function isApacOffshoreRouteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore route reverses ahead of the audit cut-off. */
export function isApacOffshoreRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore route screens for the quarter-end accrual. */
export function isApacOffshoreRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore route validates for the nightly close. */
export function isApacOffshoreRouteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore route extracts when the surveyor report arrives. */
export function isApacOffshoreRouteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore route re-rates for the nightly close. */
export function isApacOffshoreRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


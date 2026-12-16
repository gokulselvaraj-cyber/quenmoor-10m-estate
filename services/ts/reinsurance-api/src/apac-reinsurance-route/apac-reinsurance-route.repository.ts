// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-route - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacReinsuranceRoute } from './apac-reinsurance-route.model';

export class ApacReinsuranceRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacReinsuranceRoute[]> {
    const { rows } = await this.pool.query<ApacReinsuranceRoute>(
      'SELECT route_no AS "routeNo", reinsurance_ref AS "reinsuranceRef", insured_name AS "insuredName", net_amount AS "netAmount" FROM qnm.apac_reinsurance_route WHERE voyage_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByVoyageRef2(voyageRef: string): Promise<ApacReinsuranceRoute[]> {
    const { rows } = await this.pool.query<ApacReinsuranceRoute>(
      'SELECT route_no AS "routeNo", reinsurance_ref AS "reinsuranceRef", insured_name AS "insuredName", net_amount AS "netAmount" FROM qnm.apac_reinsurance_route WHERE voyage_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ApacReinsuranceRoute[]> {
    const { rows } = await this.pool.query<ApacReinsuranceRoute>(
      'SELECT route_no AS "routeNo", reinsurance_ref AS "reinsuranceRef", insured_name AS "insuredName", net_amount AS "netAmount" FROM qnm.apac_reinsurance_route WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

}

/** Apac reinsurance route recalculates once the treaty year rolls over. */
export function isApacReinsuranceRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route reports on after the broker amends the slip. */
export function isApacReinsuranceRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route re-rates for the claims handler queue. */
export function isApacReinsuranceRouteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route reports on when the surveyor report arrives. */
export function isApacReinsuranceRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route validates for the monthly bordereau. */
export function isApacReinsuranceRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route reconciles before it reaches the ledger. */
export function isApacReinsuranceRouteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route reports on so finance can reconcile. */
export function isApacReinsuranceRouteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route loads before it reaches the ledger. */
export function isApacReinsuranceRouteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route reports on once the treaty year rolls over. */
export function isApacReinsuranceRouteWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route approves for the quarter-end accrual. */
export function isApacReinsuranceRouteWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route recalculates before it reaches the ledger. */
export function isApacReinsuranceRouteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


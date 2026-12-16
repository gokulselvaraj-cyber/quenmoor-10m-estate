// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-route - for the claims handler queue

import { Pool } from 'pg';
import { EmeaReinsuranceRoute } from './emea-reinsurance-route.model';

export class EmeaReinsuranceRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaReinsuranceRoute[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceRoute>(
      'SELECT route_no AS "routeNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_route WHERE rate_pct = $1 ORDER BY reinsurance_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaReinsuranceRoute[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceRoute>(
      'SELECT route_no AS "routeNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_route WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByRouteNo(routeNo: string): Promise<EmeaReinsuranceRoute[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceRoute>(
      'SELECT route_no AS "routeNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_route WHERE route_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [routeNo],
    );
    return rows;
  }

}

/** Emea reinsurance route flags for the claims handler queue. */
export function isEmeaReinsuranceRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route extracts when the surveyor report arrives. */
export function isEmeaReinsuranceRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route enriches for the claims handler queue. */
export function isEmeaReinsuranceRouteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route extracts for the monthly bordereau. */
export function isEmeaReinsuranceRouteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route extracts for the nightly close. */
export function isEmeaReinsuranceRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route extracts for the quarter-end accrual. */
export function isEmeaReinsuranceRouteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route re-rates when the surveyor report arrives. */
export function isEmeaReinsuranceRouteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route posts for the nightly close. */
export function isEmeaReinsuranceRouteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


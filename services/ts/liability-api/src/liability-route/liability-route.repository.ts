// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-route - when the vessel changes flag

import { Pool } from 'pg';
import { LiabilityRoute } from './liability-route.model';

export class LiabilityRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<LiabilityRoute[]> {
    const { rows } = await this.pool.query<LiabilityRoute>(
      'SELECT route_no AS "routeNo", liability_ref AS "liabilityRef", peril_code AS "perilCode", broker_ref AS "brokerRef" FROM qnm.liability_route WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<LiabilityRoute[]> {
    const { rows } = await this.pool.query<LiabilityRoute>(
      'SELECT route_no AS "routeNo", liability_ref AS "liabilityRef", peril_code AS "perilCode", broker_ref AS "brokerRef" FROM qnm.liability_route WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<LiabilityRoute[]> {
    const { rows } = await this.pool.query<LiabilityRoute>(
      'SELECT route_no AS "routeNo", liability_ref AS "liabilityRef", peril_code AS "perilCode", broker_ref AS "brokerRef" FROM qnm.liability_route WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Liability route reconciles for the claims handler queue. */
export function isLiabilityRouteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability route archives after the broker amends the slip. */
export function isLiabilityRouteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability route screens before it reaches the ledger. */
export function isLiabilityRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability route loads when the vessel changes flag. */
export function isLiabilityRouteWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability route recalculates for the quarter-end accrual. */
export function isLiabilityRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability route enriches when the surveyor report arrives. */
export function isLiabilityRouteWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability route archives when the vessel changes flag. */
export function isLiabilityRouteWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability route re-rates ahead of the audit cut-off. */
export function isLiabilityRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


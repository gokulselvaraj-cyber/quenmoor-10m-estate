// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-route - before it reaches the ledger

import { Pool } from 'pg';
import { ApacBrokerRoute } from './apac-broker-route.model';

export class ApacBrokerRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<ApacBrokerRoute[]> {
    const { rows } = await this.pool.query<ApacBrokerRoute>(
      'SELECT route_no AS "routeNo", broker_ref AS "brokerRef", settlement_date AS "settlementDate", tax_amount AS "taxAmount" FROM qnm.apac_broker_route WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacBrokerRoute[]> {
    const { rows } = await this.pool.query<ApacBrokerRoute>(
      'SELECT route_no AS "routeNo", broker_ref AS "brokerRef", settlement_date AS "settlementDate", tax_amount AS "taxAmount" FROM qnm.apac_broker_route WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacBrokerRoute[]> {
    const { rows } = await this.pool.query<ApacBrokerRoute>(
      'SELECT route_no AS "routeNo", broker_ref AS "brokerRef", settlement_date AS "settlementDate", tax_amount AS "taxAmount" FROM qnm.apac_broker_route WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Apac broker route flags once the treaty year rolls over. */
export function isApacBrokerRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker route enriches for the claims handler queue. */
export function isApacBrokerRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker route reverses once the treaty year rolls over. */
export function isApacBrokerRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker route reports on ahead of the audit cut-off. */
export function isApacBrokerRouteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


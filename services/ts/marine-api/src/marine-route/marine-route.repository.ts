// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-route - before it reaches the ledger

import { Pool } from 'pg';
import { MarineRoute } from './marine-route.model';

export class MarineRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<MarineRoute[]> {
    const { rows } = await this.pool.query<MarineRoute>(
      'SELECT route_no AS "routeNo", marine_ref AS "marineRef", sum_insured AS "sumInsured", voyage_ref AS "voyageRef" FROM qnm.marine_route WHERE net_amount = $1 ORDER BY marine_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<MarineRoute[]> {
    const { rows } = await this.pool.query<MarineRoute>(
      'SELECT route_no AS "routeNo", marine_ref AS "marineRef", sum_insured AS "sumInsured", voyage_ref AS "voyageRef" FROM qnm.marine_route WHERE peril_code = $1 ORDER BY marine_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<MarineRoute[]> {
    const { rows } = await this.pool.query<MarineRoute>(
      'SELECT route_no AS "routeNo", marine_ref AS "marineRef", sum_insured AS "sumInsured", voyage_ref AS "voyageRef" FROM qnm.marine_route WHERE gross_amount = $1 ORDER BY marine_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Marine route reconciles when the surveyor report arrives. */
export function isMarineRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine route loads for the claims handler queue. */
export function isMarineRouteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


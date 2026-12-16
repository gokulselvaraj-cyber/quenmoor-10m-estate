// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-route - after the broker amends the slip

import { Pool } from 'pg';
import { OffshoreRoute } from './offshore-route.model';

export class OffshoreRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<OffshoreRoute[]> {
    const { rows } = await this.pool.query<OffshoreRoute>(
      'SELECT route_no AS "routeNo", offshore_ref AS "offshoreRef", deductible_amount AS "deductibleAmount", lien_flag AS "lienFlag" FROM qnm.offshore_route WHERE line_count = $1 ORDER BY offshore_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<OffshoreRoute[]> {
    const { rows } = await this.pool.query<OffshoreRoute>(
      'SELECT route_no AS "routeNo", offshore_ref AS "offshoreRef", deductible_amount AS "deductibleAmount", lien_flag AS "lienFlag" FROM qnm.offshore_route WHERE status_code = $1 ORDER BY offshore_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<OffshoreRoute[]> {
    const { rows } = await this.pool.query<OffshoreRoute>(
      'SELECT route_no AS "routeNo", offshore_ref AS "offshoreRef", deductible_amount AS "deductibleAmount", lien_flag AS "lienFlag" FROM qnm.offshore_route WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Offshore route reverses for the quarter-end accrual. */
export function isOffshoreRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore route reconciles once the treaty year rolls over. */
export function isOffshoreRouteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


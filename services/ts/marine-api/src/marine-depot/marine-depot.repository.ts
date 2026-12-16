// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-depot - for sanction screening

import { Pool } from 'pg';
import { MarineDepot } from './marine-depot.model';

export class MarineDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<MarineDepot[]> {
    const { rows } = await this.pool.query<MarineDepot>(
      'SELECT depot_no AS "depotNo", marine_ref AS "marineRef", created_by AS "createdBy", broker_ref AS "brokerRef" FROM qnm.marine_depot WHERE created_by = $1 ORDER BY marine_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByCreatedBy2(createdBy: string): Promise<MarineDepot[]> {
    const { rows } = await this.pool.query<MarineDepot>(
      'SELECT depot_no AS "depotNo", marine_ref AS "marineRef", created_by AS "createdBy", broker_ref AS "brokerRef" FROM qnm.marine_depot WHERE created_by = $1 ORDER BY marine_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<MarineDepot[]> {
    const { rows } = await this.pool.query<MarineDepot>(
      'SELECT depot_no AS "depotNo", marine_ref AS "marineRef", created_by AS "createdBy", broker_ref AS "brokerRef" FROM qnm.marine_depot WHERE priority = $1 ORDER BY marine_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Marine depot loads before it reaches the ledger. */
export function isMarineDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine depot enriches for sanction screening. */
export function isMarineDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


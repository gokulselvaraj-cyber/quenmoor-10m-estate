// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-peril - for sanction screening

import { Pool } from 'pg';
import { TransitPeril } from './transit-peril.model';

export class TransitPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<TransitPeril[]> {
    const { rows } = await this.pool.query<TransitPeril>(
      'SELECT peril_no AS "perilNo", transit_ref AS "transitRef", created_by AS "createdBy", port_of_loading AS "portOfLoading" FROM qnm.transit_peril WHERE created_ts = $1 ORDER BY transit_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByCreatedTs2(createdTs: string): Promise<TransitPeril[]> {
    const { rows } = await this.pool.query<TransitPeril>(
      'SELECT peril_no AS "perilNo", transit_ref AS "transitRef", created_by AS "createdBy", port_of_loading AS "portOfLoading" FROM qnm.transit_peril WHERE created_ts = $1 ORDER BY transit_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<TransitPeril[]> {
    const { rows } = await this.pool.query<TransitPeril>(
      'SELECT peril_no AS "perilNo", transit_ref AS "transitRef", created_by AS "createdBy", port_of_loading AS "portOfLoading" FROM qnm.transit_peril WHERE approved_flag = $1 ORDER BY transit_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Transit peril reconciles when the surveyor report arrives. */
export function isTransitPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit peril flags for the claims handler queue. */
export function isTransitPerilWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit peril reconciles when the vessel changes flag. */
export function isTransitPerilWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


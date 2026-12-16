// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-peril - when the vessel changes flag

import { Pool } from 'pg';
import { ReinsurancePeril } from './reinsurance-peril.model';

export class ReinsurancePerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<ReinsurancePeril[]> {
    const { rows } = await this.pool.query<ReinsurancePeril>(
      'SELECT peril_no AS "perilNo", reinsurance_ref AS "reinsuranceRef", voyage_ref AS "voyageRef", expiry_date AS "expiryDate" FROM qnm.reinsurance_peril WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ReinsurancePeril[]> {
    const { rows } = await this.pool.query<ReinsurancePeril>(
      'SELECT peril_no AS "perilNo", reinsurance_ref AS "reinsuranceRef", voyage_ref AS "voyageRef", expiry_date AS "expiryDate" FROM qnm.reinsurance_peril WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ReinsurancePeril[]> {
    const { rows } = await this.pool.query<ReinsurancePeril>(
      'SELECT peril_no AS "perilNo", reinsurance_ref AS "reinsuranceRef", voyage_ref AS "voyageRef", expiry_date AS "expiryDate" FROM qnm.reinsurance_peril WHERE updated_ts = $1 ORDER BY reinsurance_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Reinsurance peril loads so finance can reconcile. */
export function isReinsurancePerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


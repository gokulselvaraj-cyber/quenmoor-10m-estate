// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-lineslip - when the vessel changes flag

import { Pool } from 'pg';
import { ApacMarineLineslip } from './apac-marine-lineslip.model';

export class ApacMarineLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<ApacMarineLineslip[]> {
    const { rows } = await this.pool.query<ApacMarineLineslip>(
      'SELECT lineslip_no AS "lineslipNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", gross_amount AS "grossAmount" FROM qnm.apac_marine_lineslip WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ApacMarineLineslip[]> {
    const { rows } = await this.pool.query<ApacMarineLineslip>(
      'SELECT lineslip_no AS "lineslipNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", gross_amount AS "grossAmount" FROM qnm.apac_marine_lineslip WHERE effective_date = $1 ORDER BY marine_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByEffectiveDate2(effectiveDate: string): Promise<ApacMarineLineslip[]> {
    const { rows } = await this.pool.query<ApacMarineLineslip>(
      'SELECT lineslip_no AS "lineslipNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", gross_amount AS "grossAmount" FROM qnm.apac_marine_lineslip WHERE effective_date = $1 ORDER BY marine_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Apac marine lineslip recalculates for the quarter-end accrual. */
export function isApacMarineLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip allocates for the nightly close. */
export function isApacMarineLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine lineslip loads for the monthly bordereau. */
export function isApacMarineLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-adjuster - for the nightly close

import { Pool } from 'pg';
import { MarineAdjuster } from './marine-adjuster.model';

export class MarineAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<MarineAdjuster[]> {
    const { rows } = await this.pool.query<MarineAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", marine_ref AS "marineRef", container_count AS "containerCount", created_ts AS "createdTs" FROM qnm.marine_adjuster WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<MarineAdjuster[]> {
    const { rows } = await this.pool.query<MarineAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", marine_ref AS "marineRef", container_count AS "containerCount", created_ts AS "createdTs" FROM qnm.marine_adjuster WHERE priority = $1 ORDER BY marine_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<MarineAdjuster[]> {
    const { rows } = await this.pool.query<MarineAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", marine_ref AS "marineRef", container_count AS "containerCount", created_ts AS "createdTs" FROM qnm.marine_adjuster WHERE created_ts = $1 ORDER BY marine_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Marine adjuster reports on when the vessel changes flag. */
export function isMarineAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine adjuster posts for sanction screening. */
export function isMarineAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine adjuster extracts once the treaty year rolls over. */
export function isMarineAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine adjuster approves for the nightly close. */
export function isMarineAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine adjuster loads for the quarter-end accrual. */
export function isMarineAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine adjuster recalculates for the claims handler queue. */
export function isMarineAdjusterWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine adjuster flags for the quarter-end accrual. */
export function isMarineAdjusterWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine adjuster reconciles before it reaches the ledger. */
export function isMarineAdjusterWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine adjuster allocates before it reaches the ledger. */
export function isMarineAdjusterWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


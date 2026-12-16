// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-adjuster - for the nightly close

import { Pool } from 'pg';
import { ApacCargoAdjuster } from './apac-cargo-adjuster.model';

export class ApacCargoAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<ApacCargoAdjuster[]> {
    const { rows } = await this.pool.query<ApacCargoAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", cargo_ref AS "cargoRef", approved_flag AS "approvedFlag", created_ts AS "createdTs" FROM qnm.apac_cargo_adjuster WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacCargoAdjuster[]> {
    const { rows } = await this.pool.query<ApacCargoAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", cargo_ref AS "cargoRef", approved_flag AS "approvedFlag", created_ts AS "createdTs" FROM qnm.apac_cargo_adjuster WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacCargoAdjuster[]> {
    const { rows } = await this.pool.query<ApacCargoAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", cargo_ref AS "cargoRef", approved_flag AS "approvedFlag", created_ts AS "createdTs" FROM qnm.apac_cargo_adjuster WHERE peril_code = $1 ORDER BY cargo_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

}

/** Apac cargo adjuster flags once the treaty year rolls over. */
export function isApacCargoAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster reports on ahead of the audit cut-off. */
export function isApacCargoAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster enriches after the broker amends the slip. */
export function isApacCargoAdjusterWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster reports on when the surveyor report arrives. */
export function isApacCargoAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


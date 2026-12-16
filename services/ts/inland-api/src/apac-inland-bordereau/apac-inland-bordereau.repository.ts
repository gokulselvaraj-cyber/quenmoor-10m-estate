// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-bordereau - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacInlandBordereau } from './apac-inland-bordereau.model';

export class ApacInlandBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<ApacInlandBordereau[]> {
    const { rows } = await this.pool.query<ApacInlandBordereau>(
      'SELECT bordereau_no AS "bordereauNo", inland_ref AS "inlandRef", approved_flag AS "approvedFlag", cargo_class AS "cargoClass" FROM qnm.apac_inland_bordereau WHERE created_ts = $1 ORDER BY inland_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacInlandBordereau[]> {
    const { rows } = await this.pool.query<ApacInlandBordereau>(
      'SELECT bordereau_no AS "bordereauNo", inland_ref AS "inlandRef", approved_flag AS "approvedFlag", cargo_class AS "cargoClass" FROM qnm.apac_inland_bordereau WHERE sum_insured = $1 ORDER BY inland_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByCreatedTs2(createdTs: string): Promise<ApacInlandBordereau[]> {
    const { rows } = await this.pool.query<ApacInlandBordereau>(
      'SELECT bordereau_no AS "bordereauNo", inland_ref AS "inlandRef", approved_flag AS "approvedFlag", cargo_class AS "cargoClass" FROM qnm.apac_inland_bordereau WHERE created_ts = $1 ORDER BY inland_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Apac inland bordereau re-rates for the nightly close. */
export function isApacInlandBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau approves when the vessel changes flag. */
export function isApacInlandBordereauWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau enriches when the surveyor report arrives. */
export function isApacInlandBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau validates for the nightly close. */
export function isApacInlandBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


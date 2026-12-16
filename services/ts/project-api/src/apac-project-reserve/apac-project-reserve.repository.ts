// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-reserve - when the vessel changes flag

import { Pool } from 'pg';
import { ApacProjectReserve } from './apac-project-reserve.model';

export class ApacProjectReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<ApacProjectReserve[]> {
    const { rows } = await this.pool.query<ApacProjectReserve>(
      'SELECT reserve_no AS "reserveNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", port_of_loading AS "portOfLoading" FROM qnm.apac_project_reserve WHERE country_code = $1 ORDER BY project_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<ApacProjectReserve[]> {
    const { rows } = await this.pool.query<ApacProjectReserve>(
      'SELECT reserve_no AS "reserveNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", port_of_loading AS "portOfLoading" FROM qnm.apac_project_reserve WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacProjectReserve[]> {
    const { rows } = await this.pool.query<ApacProjectReserve>(
      'SELECT reserve_no AS "reserveNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", port_of_loading AS "portOfLoading" FROM qnm.apac_project_reserve WHERE deductible_amount = $1 ORDER BY project_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Apac project reserve recalculates for the claims handler queue. */
export function isApacProjectReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project reserve posts after the broker amends the slip. */
export function isApacProjectReserveWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


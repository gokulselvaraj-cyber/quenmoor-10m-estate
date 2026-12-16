// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-container - for the nightly close

import { Pool } from 'pg';
import { ReinsuranceContainer } from './reinsurance-container.model';

export class ReinsuranceContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<ReinsuranceContainer[]> {
    const { rows } = await this.pool.query<ReinsuranceContainer>(
      'SELECT container_no AS "containerNo", reinsurance_ref AS "reinsuranceRef", effective_date AS "effectiveDate", gross_amount AS "grossAmount" FROM qnm.reinsurance_container WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ReinsuranceContainer[]> {
    const { rows } = await this.pool.query<ReinsuranceContainer>(
      'SELECT container_no AS "containerNo", reinsurance_ref AS "reinsuranceRef", effective_date AS "effectiveDate", gross_amount AS "grossAmount" FROM qnm.reinsurance_container WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ReinsuranceContainer[]> {
    const { rows } = await this.pool.query<ReinsuranceContainer>(
      'SELECT container_no AS "containerNo", reinsurance_ref AS "reinsuranceRef", effective_date AS "effectiveDate", gross_amount AS "grossAmount" FROM qnm.reinsurance_container WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Reinsurance container recalculates so finance can reconcile. */
export function isReinsuranceContainerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance container approves for the claims handler queue. */
export function isReinsuranceContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


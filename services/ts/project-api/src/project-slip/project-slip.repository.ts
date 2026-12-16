// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-slip - for the nightly close

import { Pool } from 'pg';
import { ProjectSlip } from './project-slip.model';

export class ProjectSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findBySlipNo(slipNo: string): Promise<ProjectSlip[]> {
    const { rows } = await this.pool.query<ProjectSlip>(
      'SELECT slip_no AS "slipNo", project_ref AS "projectRef", currency_code AS "currencyCode", net_amount AS "netAmount" FROM qnm.project_slip WHERE slip_no = $1 ORDER BY project_ref LIMIT 500',
      [slipNo],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ProjectSlip[]> {
    const { rows } = await this.pool.query<ProjectSlip>(
      'SELECT slip_no AS "slipNo", project_ref AS "projectRef", currency_code AS "currencyCode", net_amount AS "netAmount" FROM qnm.project_slip WHERE settlement_date = $1 ORDER BY project_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ProjectSlip[]> {
    const { rows } = await this.pool.query<ProjectSlip>(
      'SELECT slip_no AS "slipNo", project_ref AS "projectRef", currency_code AS "currencyCode", net_amount AS "netAmount" FROM qnm.project_slip WHERE currency_code = $1 ORDER BY project_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Project slip reverses once the treaty year rolls over. */
export function isProjectSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project slip re-rates before it reaches the ledger. */
export function isProjectSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


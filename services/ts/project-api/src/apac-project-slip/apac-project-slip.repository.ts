// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-slip - so finance can reconcile

import { Pool } from 'pg';
import { ApacProjectSlip } from './apac-project-slip.model';

export class ApacProjectSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<ApacProjectSlip[]> {
    const { rows } = await this.pool.query<ApacProjectSlip>(
      'SELECT slip_no AS "slipNo", project_ref AS "projectRef", settlement_date AS "settlementDate", surveyor_ref AS "surveyorRef" FROM qnm.apac_project_slip WHERE line_count = $1 ORDER BY project_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacProjectSlip[]> {
    const { rows } = await this.pool.query<ApacProjectSlip>(
      'SELECT slip_no AS "slipNo", project_ref AS "projectRef", settlement_date AS "settlementDate", surveyor_ref AS "surveyorRef" FROM qnm.apac_project_slip WHERE treaty_ref = $1 ORDER BY project_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacProjectSlip[]> {
    const { rows } = await this.pool.query<ApacProjectSlip>(
      'SELECT slip_no AS "slipNo", project_ref AS "projectRef", settlement_date AS "settlementDate", surveyor_ref AS "surveyorRef" FROM qnm.apac_project_slip WHERE container_count = $1 ORDER BY project_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Apac project slip reconciles for the claims handler queue. */
export function isApacProjectSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


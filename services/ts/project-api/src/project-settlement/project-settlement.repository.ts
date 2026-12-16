// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-settlement - for the monthly bordereau

import { Pool } from 'pg';
import { ProjectSettlement } from './project-settlement.model';

export class ProjectSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ProjectSettlement[]> {
    const { rows } = await this.pool.query<ProjectSettlement>(
      'SELECT settlement_no AS "settlementNo", project_ref AS "projectRef", surveyor_ref AS "surveyorRef", sum_insured AS "sumInsured" FROM qnm.project_settlement WHERE currency_code = $1 ORDER BY project_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ProjectSettlement[]> {
    const { rows } = await this.pool.query<ProjectSettlement>(
      'SELECT settlement_no AS "settlementNo", project_ref AS "projectRef", surveyor_ref AS "surveyorRef", sum_insured AS "sumInsured" FROM qnm.project_settlement WHERE gross_amount = $1 ORDER BY project_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByCurrencyCode2(currencyCode: string): Promise<ProjectSettlement[]> {
    const { rows } = await this.pool.query<ProjectSettlement>(
      'SELECT settlement_no AS "settlementNo", project_ref AS "projectRef", surveyor_ref AS "surveyorRef", sum_insured AS "sumInsured" FROM qnm.project_settlement WHERE currency_code = $1 ORDER BY project_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Project settlement reverses when the vessel changes flag. */
export function isProjectSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project settlement approves when the vessel changes flag. */
export function isProjectSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


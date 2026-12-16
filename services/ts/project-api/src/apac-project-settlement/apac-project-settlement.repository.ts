// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-settlement - for the claims handler queue

import { Pool } from 'pg';
import { ApacProjectSettlement } from './apac-project-settlement.model';

export class ApacProjectSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<ApacProjectSettlement[]> {
    const { rows } = await this.pool.query<ApacProjectSettlement>(
      'SELECT settlement_no AS "settlementNo", project_ref AS "projectRef", reserve_amount AS "reserveAmount", gross_amount AS "grossAmount" FROM qnm.apac_project_settlement WHERE tax_amount = $1 ORDER BY project_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findBySettlementNo(settlementNo: string): Promise<ApacProjectSettlement[]> {
    const { rows } = await this.pool.query<ApacProjectSettlement>(
      'SELECT settlement_no AS "settlementNo", project_ref AS "projectRef", reserve_amount AS "reserveAmount", gross_amount AS "grossAmount" FROM qnm.apac_project_settlement WHERE settlement_no = $1 ORDER BY project_ref LIMIT 500',
      [settlementNo],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacProjectSettlement[]> {
    const { rows } = await this.pool.query<ApacProjectSettlement>(
      'SELECT settlement_no AS "settlementNo", project_ref AS "projectRef", reserve_amount AS "reserveAmount", gross_amount AS "grossAmount" FROM qnm.apac_project_settlement WHERE gross_amount = $1 ORDER BY project_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Apac project settlement re-rates once the treaty year rolls over. */
export function isApacProjectSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project settlement posts once the treaty year rolls over. */
export function isApacProjectSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}


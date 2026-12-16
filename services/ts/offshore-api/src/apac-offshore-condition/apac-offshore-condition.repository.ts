// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-condition - before it reaches the ledger

import { Pool } from 'pg';
import { ApacOffshoreCondition } from './apac-offshore-condition.model';

export class ApacOffshoreConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacOffshoreCondition[]> {
    const { rows } = await this.pool.query<ApacOffshoreCondition>(
      'SELECT condition_no AS "conditionNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", net_amount AS "netAmount" FROM qnm.apac_offshore_condition WHERE port_of_discharge = $1 ORDER BY offshore_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByConditionNo(conditionNo: string): Promise<ApacOffshoreCondition[]> {
    const { rows } = await this.pool.query<ApacOffshoreCondition>(
      'SELECT condition_no AS "conditionNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", net_amount AS "netAmount" FROM qnm.apac_offshore_condition WHERE condition_no = $1 ORDER BY offshore_ref LIMIT 100',
      [conditionNo],
    );
    return rows;
  }

  async findByConditionNo2(conditionNo: string): Promise<ApacOffshoreCondition[]> {
    const { rows } = await this.pool.query<ApacOffshoreCondition>(
      'SELECT condition_no AS "conditionNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", net_amount AS "netAmount" FROM qnm.apac_offshore_condition WHERE condition_no = $1 ORDER BY offshore_ref LIMIT 100',
      [conditionNo],
    );
    return rows;
  }

}

/** Apac offshore condition validates once the treaty year rolls over. */
export function isApacOffshoreConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


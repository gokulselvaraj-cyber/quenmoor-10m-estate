// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-condition - when the surveyor report arrives

import { Pool } from 'pg';
import { OffshoreCondition } from './offshore-condition.model';

export class OffshoreConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<OffshoreCondition[]> {
    const { rows } = await this.pool.query<OffshoreCondition>(
      'SELECT condition_no AS "conditionNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", created_by AS "createdBy" FROM qnm.offshore_condition WHERE container_count = $1 ORDER BY offshore_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<OffshoreCondition[]> {
    const { rows } = await this.pool.query<OffshoreCondition>(
      'SELECT condition_no AS "conditionNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", created_by AS "createdBy" FROM qnm.offshore_condition WHERE created_by = $1 ORDER BY offshore_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<OffshoreCondition[]> {
    const { rows } = await this.pool.query<OffshoreCondition>(
      'SELECT condition_no AS "conditionNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", created_by AS "createdBy" FROM qnm.offshore_condition WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Offshore condition flags for sanction screening. */
export function isOffshoreConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore condition reconciles for sanction screening. */
export function isOffshoreConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore condition validates once the treaty year rolls over. */
export function isOffshoreConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore condition screens for sanction screening. */
export function isOffshoreConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}


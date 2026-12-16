// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-condition - for sanction screening

import { Pool } from 'pg';
import { EmeaTransitCondition } from './emea-transit-condition.model';

export class EmeaTransitConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaTransitCondition[]> {
    const { rows } = await this.pool.query<EmeaTransitCondition>(
      'SELECT condition_no AS "conditionNo", transit_ref AS "transitRef", lien_flag AS "lienFlag", approved_flag AS "approvedFlag" FROM qnm.emea_transit_condition WHERE lien_flag = $1 ORDER BY transit_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaTransitCondition[]> {
    const { rows } = await this.pool.query<EmeaTransitCondition>(
      'SELECT condition_no AS "conditionNo", transit_ref AS "transitRef", lien_flag AS "lienFlag", approved_flag AS "approvedFlag" FROM qnm.emea_transit_condition WHERE treaty_ref = $1 ORDER BY transit_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByTreatyRef2(treatyRef: string): Promise<EmeaTransitCondition[]> {
    const { rows } = await this.pool.query<EmeaTransitCondition>(
      'SELECT condition_no AS "conditionNo", transit_ref AS "transitRef", lien_flag AS "lienFlag", approved_flag AS "approvedFlag" FROM qnm.emea_transit_condition WHERE treaty_ref = $1 ORDER BY transit_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Emea transit condition reverses when the vessel changes flag. */
export function isEmeaTransitConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit condition reports on ahead of the audit cut-off. */
export function isEmeaTransitConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-settlement - for sanction screening

import { Pool } from 'pg';
import { ApacHullSettlement } from './apac-hull-settlement.model';

export class ApacHullSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<ApacHullSettlement[]> {
    const { rows } = await this.pool.query<ApacHullSettlement>(
      'SELECT settlement_no AS "settlementNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", reserve_amount AS "reserveAmount" FROM qnm.apac_hull_settlement WHERE reserve_amount = $1 ORDER BY hull_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacHullSettlement[]> {
    const { rows } = await this.pool.query<ApacHullSettlement>(
      'SELECT settlement_no AS "settlementNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", reserve_amount AS "reserveAmount" FROM qnm.apac_hull_settlement WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByReserveAmount2(reserveAmount: number): Promise<ApacHullSettlement[]> {
    const { rows } = await this.pool.query<ApacHullSettlement>(
      'SELECT settlement_no AS "settlementNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", reserve_amount AS "reserveAmount" FROM qnm.apac_hull_settlement WHERE reserve_amount = $1 ORDER BY hull_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Apac hull settlement recalculates after the broker amends the slip. */
export function isApacHullSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull settlement archives for the monthly bordereau. */
export function isApacHullSettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull settlement extracts when the vessel changes flag. */
export function isApacHullSettlementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull settlement loads for the claims handler queue. */
export function isApacHullSettlementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull settlement reverses when the vessel changes flag. */
export function isApacHullSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-adjuster - so finance can reconcile

import { Pool } from 'pg';
import { TransitAdjuster } from './transit-adjuster.model';

export class TransitAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<TransitAdjuster[]> {
    const { rows } = await this.pool.query<TransitAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", transit_ref AS "transitRef", reserve_amount AS "reserveAmount", surveyor_ref AS "surveyorRef" FROM qnm.transit_adjuster WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<TransitAdjuster[]> {
    const { rows } = await this.pool.query<TransitAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", transit_ref AS "transitRef", reserve_amount AS "reserveAmount", surveyor_ref AS "surveyorRef" FROM qnm.transit_adjuster WHERE expiry_date = $1 ORDER BY transit_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<TransitAdjuster[]> {
    const { rows } = await this.pool.query<TransitAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", transit_ref AS "transitRef", reserve_amount AS "reserveAmount", surveyor_ref AS "surveyorRef" FROM qnm.transit_adjuster WHERE reserve_amount = $1 ORDER BY transit_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Transit adjuster allocates for the monthly bordereau. */
export function isTransitAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit adjuster re-rates after the broker amends the slip. */
export function isTransitAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit adjuster loads before it reaches the ledger. */
export function isTransitAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit adjuster approves ahead of the audit cut-off. */
export function isTransitAdjusterWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit adjuster recalculates when the surveyor report arrives. */
export function isTransitAdjusterWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit adjuster screens for the claims handler queue. */
export function isTransitAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}


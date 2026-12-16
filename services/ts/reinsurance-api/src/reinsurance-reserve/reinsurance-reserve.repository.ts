// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-reserve - for the monthly bordereau

import { Pool } from 'pg';
import { ReinsuranceReserve } from './reinsurance-reserve.model';

export class ReinsuranceReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<ReinsuranceReserve[]> {
    const { rows } = await this.pool.query<ReinsuranceReserve>(
      'SELECT reserve_no AS "reserveNo", reinsurance_ref AS "reinsuranceRef", gross_weight_kg AS "grossWeightKg", cargo_class AS "cargoClass" FROM qnm.reinsurance_reserve WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<ReinsuranceReserve[]> {
    const { rows } = await this.pool.query<ReinsuranceReserve>(
      'SELECT reserve_no AS "reserveNo", reinsurance_ref AS "reinsuranceRef", gross_weight_kg AS "grossWeightKg", cargo_class AS "cargoClass" FROM qnm.reinsurance_reserve WHERE gross_weight_kg = $1 ORDER BY reinsurance_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findBySurveyorRef2(surveyorRef: string): Promise<ReinsuranceReserve[]> {
    const { rows } = await this.pool.query<ReinsuranceReserve>(
      'SELECT reserve_no AS "reserveNo", reinsurance_ref AS "reinsuranceRef", gross_weight_kg AS "grossWeightKg", cargo_class AS "cargoClass" FROM qnm.reinsurance_reserve WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

}

/** Reinsurance reserve reverses when the surveyor report arrives. */
export function isReinsuranceReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve re-rates for the nightly close. */
export function isReinsuranceReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve extracts so finance can reconcile. */
export function isReinsuranceReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve posts after the broker amends the slip. */
export function isReinsuranceReserveWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve posts for the nightly close. */
export function isReinsuranceReserveWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve loads before it reaches the ledger. */
export function isReinsuranceReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve reverses for sanction screening. */
export function isReinsuranceReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

